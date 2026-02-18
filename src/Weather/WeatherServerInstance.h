// ============================================================================
// WeatherServerInstance.h
// ============================================================================
//
// Individual weather request handler instance.
// Manages a single HTTP connection and coordinates weather data fetching.
//
// Each instance processes one weather request from start to finish, handling
// the complete lifecycle from request parsing to response delivery.
//
// ============================================================================

#ifndef __WeatherServerInstance_h_
#define __WeatherServerInstance_h_

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include "WeatherRequest.h"
#include "TaskScheduler.h"
#include "Utils.h"
#include "HTTPServerConnection.h"
#include "WeatherData.h"

typedef struct
{
	HTTPServerConnection *connection;
	int completed;

} WeatherServerInstance;

// Initialize weather server instance with existing struct
//
// Params:
//   _Instance   - Pre-allocated WeatherServerInstance struct
//   _Connection - HTTP connection to handle
// Returns: 0 on success, -1 on failure
int WeatherServerInstance_Initiate(WeatherServerInstance *_Instance, HTTPServerConnection *_Connection);

// Initialize weather server instance with pointer allocation
//
// Params:
//   _Connection  - HTTP connection to handle
//   _InstancePtr - Pointer to instance pointer (will be allocated)
// Returns: 0 on success, -1 on failure
int WeatherServerInstance_InitiatePtr(HTTPServerConnection *_Connection, WeatherServerInstance **_InstancePtr);

// Process work for this weather request instance
//
// Params:
//   _Instance - Instance to process
//   _MonTime  - Monotonic timestamp for timing operations
void WeatherServerInstance_Work(WeatherServerInstance *_Instance, uint64_t _MonTime);

// Dispose of weather server instance
//
// Params:
//   _Instance - Instance to dispose
void WeatherServerInstance_Dispose(WeatherServerInstance *_Instance);

// Dispose of weather server instance with pointer cleanup
//
// Params:
//   _InstancePtr - Pointer to instance pointer (will be set to NULL)
void WeatherServerInstance_DisposePtr(WeatherServerInstance **_InstancePtr);

#endif //__WeatherServerInstance_h_
