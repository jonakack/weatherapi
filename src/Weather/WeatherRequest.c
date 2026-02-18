#include "WeatherRequest.h"
#include "TaskScheduler.h"
#include "Utils.h"

RouteResult WeatherRequest_HandleRequest(HTTPServerConnection *_Connection)
{
    if (_Connection == NULL || _Connection->url == NULL)
    {
        HTTPResponse_SetErrorResponse(_Connection, STATUS_BAD_REQUEST, "Invalid request parameters");
        return ROUTE_BAD_REQUEST;
    }

    WeatherData *Data = WeatherData_ParseRequest(_Connection->url);
    if (Data == NULL)
    {
        HTTPResponse_SetErrorResponse(_Connection, STATUS_BAD_REQUEST, "Invalid request parameters");
        return ROUTE_BAD_REQUEST;
    }

    char filename[256];
    char url[256];

    // Initialize cache struct
    CacheConfig Cache;
    // Route based on URL path
    if (Compare_Url(_Connection->url, "/api/v1/geo"))
    {
        strcpy(filename, Data->city);
        Cache.basePath = "src/Weather/Cache/Geodata";
        Cache.ttlSeconds = 131400; // Update city requests every 3 months
        snprintf(url, sizeof(url), "/v1/search?name=%s", Data->city);
    }
    else if (Compare_Url(_Connection->url, "/api/v1/weather"))
    {
        snprintf(filename, sizeof(filename), "%s_%s", Data->latitude, Data->longitude);
        Cache.basePath = "src/Weather/Cache/Weatherdata";
        Cache.ttlSeconds = 900; // Update Weatherdata every 15 minutes
        snprintf(url, sizeof(url), "/v1/forecast?latitude=%s&longitude=%s&current_weather=true",
                 Data->latitude, Data->longitude);
    }
    else
    {
        HTTPResponse_SetErrorResponse(_Connection,
                                      STATUS_NOT_FOUND,
                                      "Endpoint not found");
        return ROUTE_NOT_FOUND;
    }

    int cacheStatus = Cache_Check(filename, &Cache);

    if (cacheStatus == UP_TO_DATE)
    {
        // Convert to JSON from cached file
        char *jsonResponse = Cache_Load(filename, &Cache);
        if (jsonResponse != NULL)
        {
            // Cache hit - send response immediately
            HTTPResponse_SetJsonResponse(_Connection, jsonResponse);
            free(jsonResponse);
            WeatherData_Dispose(Data);
            return ROUTE_SUCCESS;
        }
        printf("Failed to read cache, fetching new data\n");
    }

    // Cache miss - start async request
    printf("Fetching new data for: %s\n", filename);

    // Create async context
    WeatherRequestContext *context = malloc(sizeof(WeatherRequestContext));
    if (context == NULL)
    {
        WeatherData_Dispose(Data);
        HTTPResponse_SetErrorResponse(_Connection, STATUS_INTERNAL_SERVER_ERROR, "Internal server error");
        return ROUTE_INTERNAL_ERROR;
    }

    context->connection = _Connection;
    context->cacheConfig = Cache;
    strncpy(context->cacheKey, filename, sizeof(context->cacheKey) - 1);
    context->cacheKey[sizeof(context->cacheKey) - 1] = '\0';

    // Store context in HTTPClient (we'll use a custom wrapper)
    HTTPClient *client = malloc(sizeof(HTTPClient));
    if (client == NULL)
    {
        free(context);
        WeatherData_Dispose(Data);
        HTTPResponse_SetErrorResponse(_Connection, STATUS_INTERNAL_SERVER_ERROR, "Internal server error");
        return ROUTE_INTERNAL_ERROR;
    }

    HTTPClient_Initiate(client, _Connection->scheduler);
    strncpy(client->host, "api.open-meteo.com", sizeof(client->host) - 1);
    strncpy(client->port, "80", sizeof(client->port) - 1);
    client->weatherData = Data;
    // Store context in weather data so callback can access it
    Data->context = context;

    if (HTTPClient_GET(client, url, WeatherRequest_OnComplete) != 0)
    {
        free(context);
        free(client);
        WeatherData_Dispose(Data);
        HTTPResponse_SetErrorResponse(_Connection, STATUS_INTERNAL_SERVER_ERROR, "Failed to start request");
        return ROUTE_INTERNAL_ERROR;
    }

    // Request started successfully - response will be sent by callback
    return ROUTE_PENDING;
}

// Async callback for geo data completion
void WeatherRequest_OnComplete(HTTPClient *_Client, const char *_Event)
{
    if (strcmp(_Event, "complete") != 0 || _Client == NULL)
    {
        return;
    }

    WeatherData *Data = _Client->weatherData;
    if (Data == NULL || Data->context == NULL)
    {
        // Something went wrong - cleanup what we can
        // HTTPClient task and buffer will be cleaned up by state machine
        return;
    }

    WeatherRequestContext *context = (WeatherRequestContext *)Data->context;

    // Convert HTTP response to JSON
    char *jsonResponse = WeatherData_HttpResponseToJson((char *)_Client->buffer);

    if (jsonResponse != NULL)
    {
        // Save to cache
        if (Cache_Save(context->cacheKey, jsonResponse, &context->cacheConfig) != 0)
        {
            printf("Warning: Failed to save data to cache\n");
        }

        // Set response on connection
        HTTPResponse_SetJsonResponse(context->connection, jsonResponse);
        free(jsonResponse);
    }
    else
    {
        // Failed to parse response
        HTTPResponse_SetErrorResponse(context->connection, STATUS_INTERNAL_SERVER_ERROR, "Failed to process geo data");
    }

    // Cleanup our allocated resources
    free(context);
    WeatherData_Dispose(Data);

    // Cleanup HTTPClient - we do it here to avoid state machine trying to do it
    // Destroy task
    if (_Client->task != NULL)
    {
        TaskScheduler_DestroyTask(_Client->scheduler, _Client->task);
        _Client->task = NULL; // Prevent double-destroy in Close state
    }

    // Free buffer
    if (_Client->buffer != NULL)
    {
        free(_Client->buffer);
        _Client->buffer = NULL;
    }

    // Disconnect TCP
    TCPClient_Disconnect(&_Client->tcpClient);

    // Free HTTPClient structure itself
    free(_Client);
}

int WeatherRequest_ParseHTTPRequest(const char *_RequestLine, HTTPRequest *_ParsedRequest)
{
    if (!_RequestLine || !_ParsedRequest)
    {
        return -1;
    }

    // Initialize the struct
    memset(_ParsedRequest, 0, sizeof(HTTPRequest));

    // Copy request line for parsing (strtok modifies the string)
    char request_copy[1024];
    strncpy(request_copy, _RequestLine, sizeof(request_copy) - 1);
    request_copy[sizeof(request_copy) - 1] = '\0';

    // Parse: "GET /api/v1/weather?lat=59.3293&lon=18.0686 HTTP/1.1"
    char *token;

    // Get method (GET, POST, etc.)
    token = strtok(request_copy, " ");
    if (token)
    {
        strncpy(_ParsedRequest->method, token, sizeof(_ParsedRequest->method) - 1);
    }

    // Get URL (path + query string)
    token = strtok(NULL, " ");
    if (token)
    {
        // Split path and query string at '?'
        char *query_start = strchr(token, '?');
        if (query_start)
        {
            // Copy path (everything before '?')
            size_t path_len = query_start - token;
            strncpy(_ParsedRequest->path, token,
                    path_len < sizeof(_ParsedRequest->path) - 1 ? path_len : sizeof(_ParsedRequest->path) - 1);

            // Copy query string (everything after '?')
            strncpy(_ParsedRequest->query_string, query_start + 1, sizeof(_ParsedRequest->query_string) - 1);
        }
        else
        {
            // No query string, just path
            strncpy(_ParsedRequest->path, token, sizeof(_ParsedRequest->path) - 1);
        }
    }

    // Get HTTP version
    token = strtok(NULL, " ");
    if (token)
    {
        strncpy(_ParsedRequest->version, token, sizeof(_ParsedRequest->version) - 1);
    }

    return 0; // Success
}