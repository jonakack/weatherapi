// ============================================================================
// WeatherData.c
// ============================================================================
//
// Weather data parsing and HTTP response handling.
// Validates coordinates and city names, converts HTTP responses to JSON.
//
// ============================================================================
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "HTTPClient.h"
#include "WeatherData.h"
#include "Utils.h"

WeatherData *WeatherData_ParseRequest(const char *_Url)
{

    // Allocate Data structure
    WeatherData *data = (WeatherData *)calloc(1, sizeof(WeatherData));
    if (!data)
        return NULL;

    // Initialize flags
    data->requestComplete = 0;

    // Get parameters
    char *cityRaw = Get_QueryParam(_Url, "city");
    data->latitude = Get_QueryParam(_Url, "lat");
    data->longitude = Get_QueryParam(_Url, "lon");
    // If it's a GeoRequest
    if (cityRaw)
    {
        // URL-decode
        data->city = Replace_SwedishChars(Url_Decode(cityRaw));
        free(cityRaw);

        if (!data->city)
        {
            WeatherData_Dispose(data);
            return NULL;
        }

        // Validate city name
        if (!Validate_CityName(data->city))
        {
            printf("Invalid city name: %s\n", data->city);
            WeatherData_Dispose(data);
            return NULL;
        }
        return data;
    }

    // If it's a WeatherRequest
    if (data->latitude && data->longitude)
    {
        // Validate latitude
        if (!data->latitude || !Validate_Latitude(data->latitude))
        {
            printf("Invalid latitude: %s\n", data->latitude ? data->latitude : "NULL");
            WeatherData_Dispose(data);
            return NULL;
        }
        // Validate longitude
        if (!data->longitude || !Validate_Longitude(data->longitude))
        {
            printf("Invalid longitude: %s\n", data->longitude ? data->longitude : "NULL");
            WeatherData_Dispose(data);
            return NULL;
        }
        return data;
    }
    else
        return NULL;
}

// Shared function to parse HTTP _Response to clean JSON
char *WeatherData_HttpResponseToJson(const char *_Response)
{
    if (!_Response)
        return NULL;

    // Find the end of HTTP headers
    char *bodyStart = strstr(_Response, "\r\n\r\n");
    if (!bodyStart)
    {
        // No headers found, assume the entire _Response is the body
        bodyStart = (char *)_Response;
    }
    else
    {
        // Skip past \r\n\r\n
        bodyStart += 4;
    }

    // Check if this is chunked encoding by looking for hex digits followed by newline
    char *firstNewLine = strchr(bodyStart, '\n');
    if (firstNewLine && firstNewLine > bodyStart)
    {
        // Check if the line before newline contains only hex digits (chunk size)
        char *lineStart = bodyStart;
        int isChunked = 1;

        // Skip any \r at the start
        while (*lineStart == '\r')
            lineStart++;

        // Check if we have hex digits
        for (char *p = lineStart; p < firstNewLine && *p != '\r'; p++)
        {
            if (!((*p >= '0' && *p <= '9') || (*p >= 'a' && *p <= 'f') || (*p >= 'A' && *p <= 'F')))
            {
                isChunked = 0;
                break;
            }
        }

        if (isChunked && lineStart < firstNewLine)
        {
            // This is chunked encoding - skip the chunk size line
            char *jsonStart = firstNewLine + 1;

            // Find the end of JSON data (before the final "0" chunk)
            char *jsonEnd = strstr(jsonStart, "\r\n0\r\n");
            if (!jsonEnd)
            {
                jsonEnd = strstr(jsonStart, "\n0\n");
            }
            if (!jsonEnd)
            {
                jsonEnd = strstr(jsonStart, "\n0\r\n");
            }

            // If we can't find the end marker, use the rest of the string
            if (!jsonEnd)
            {
                jsonEnd = jsonStart + strlen(jsonStart);
            }

            // Calculate JSON length
            size_t jsonLen = jsonEnd - jsonStart;

            // Remove trailing whitespace/newlines
            while (jsonLen > 0 && (jsonStart[jsonLen - 1] == '\r' || jsonStart[jsonLen - 1] == '\n'))
            {
                jsonLen--;
            }

            // Allocate and copy clean JSON
            char *json = (char *)malloc(jsonLen + 1);
            if (!json)
                return NULL;

            strncpy(json, jsonStart, jsonLen);
            json[jsonLen] = '\0';

            return json;
        }
    }

    // Not chunked encoding - treat as regular response
    size_t bodyLen = strlen(bodyStart);
    char *json = (char *)malloc(bodyLen + 1);
    if (!json)
        return NULL;

    memcpy(json, bodyStart, bodyLen);
    json[bodyLen] = '\0';
    return json;
}

void WeatherData_Dispose(WeatherData *_Data)
{
    if (!_Data)
        return;

    // Free all variables in struct
    if (_Data->city)
        free(_Data->city);
    if (_Data->latitude)
        free(_Data->latitude);
    if (_Data->longitude)
        free(_Data->longitude);
    if (_Data->response)
        free(_Data->response);

    free(_Data);
}