// ============================================================================
// WeatherData.h
// ============================================================================
//
// Weather data structure and parsing utilities.
// Handles URL parsing, HTTP response conversion, and data management.
//
// ============================================================================
#ifndef __WeatherData_h_
#define __WeatherData_h_

#include "HTTPServerConnection.h"

// Weather request data container
typedef struct
{
    char *city;              // City name for geocoding requests
    char *latitude;          // Latitude coordinate
    char *longitude;         // Longitude coordinate
    char *response;          // Raw HTTP response data

    int requestComplete;     // Request completion flag
    void *context;           // User context for async operations

} WeatherData;

// Parse URL query parameters into weather data structure
// Returns: Allocated WeatherData struct (caller must free), or NULL on error
WeatherData *WeatherData_ParseRequest(const char *_Url);

// Extract JSON body from HTTP response
// Returns: Allocated JSON string (caller must free), or NULL on error
char *WeatherData_HttpResponseToJson(const char *_Response);

// Free weather data structure and all associated strings
void WeatherData_Dispose(WeatherData *_Data);

#endif // __WeatherData_h_