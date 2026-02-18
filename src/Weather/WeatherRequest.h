// ============================================================================
// WeatherRequest.h
// ============================================================================
//
// HTTP request handler for weather API endpoints. Processes incoming weather
// requests, manages caching, and coordinates with external weather services.
//
// Architecture:
// - Route parsing and validation
// - Cache integration for weather data
// - Async weather data fetching via HTTPClient
// - Response formatting and error handling
//
// ============================================================================

#ifndef __WeatherRequest_h_
#define __WeatherRequest_h_

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "HTTPResponse.h"
#include "HTTPServerConnection.h"
#include "WeatherData.h"
#include "HTTPClient.h"
#include "Cache.h"
#include "Utils.h"

// Routing result codes
typedef enum
{
    ROUTE_SUCCESS = 0,
    ROUTE_NOT_FOUND = -1,
    ROUTE_BAD_REQUEST = -2,
    ROUTE_INTERNAL_ERROR = -3,
    ROUTE_PENDING = 1 // Request is being processed asynchronously
} RouteResult;

// Async context for weather requests
typedef struct
{
    HTTPServerConnection *connection;
    CacheConfig cacheConfig;
    char cacheKey[256];
} WeatherRequestContext;

// Handle incoming HTTP request and send appropriate response to client
//
// Parses request, checks cache, initiates async weather fetch if needed.
//
// Params:
//   _Connection - Active HTTP server connection
// Returns: RouteResult indicating success, error, or pending async operation
RouteResult WeatherRequest_HandleRequest(HTTPServerConnection *_Connection);

typedef struct
{
    char method[16];        // GET, POST, etc.
    char path[256];         // /api/v1/weather
    char query_string[512]; // lat=59.3293&lon=18.0686
    char version[16];       // HTTP/1.1
} HTTPRequest;

// Async callback invoked when weather data fetch completes
//
// Params:
//   _Client - HTTP client that completed the request
//   _Event  - Event type (e.g., "complete", "error")
void WeatherRequest_OnComplete(HTTPClient *_Client, const char *_Event);

#endif // __WeatherRequest_h_
