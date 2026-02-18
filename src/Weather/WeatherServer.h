// ============================================================================
// WeatherServer.h
// ============================================================================
//
// High-level weather server that manages HTTP connections and coordinates
// multiple concurrent weather request instances.
//
// Architecture:
// - Uses HTTPServer for connection management
// - Creates WeatherServerInstance for each request
// - Runs background task to process instances and cleanup completed ones
//
// ============================================================================

#ifndef __WeatherServer_h_
#define __WeatherServer_h_

#include "TaskScheduler.h"
#include "LinkedList.h"
#include "HTTPServer.h"
#include "WeatherServerInstance.h"

typedef struct
{
	HTTPServer httpServer;

	LinkedList *instances;

	Task *task;
	TaskScheduler *scheduler; // Reference to task scheduler

} WeatherServer;

// Initialize weather server with existing struct
//
// Sets up HTTP server, instance list, and background processing task.
//
// Params:
//   _Server    - Pre-allocated WeatherServer struct
//   _Scheduler - Task scheduler for async operations
// Returns: 0 on success, -1 if scheduler is NULL
int WeatherServer_Initiate(WeatherServer *_Server, TaskScheduler *_Scheduler);
int WeatherServer_InitiatePtr(WeatherServer **_ServerPtr, TaskScheduler *_Scheduler);

void WeatherServer_Dispose(WeatherServer *_Server);
void WeatherServer_DisposePtr(WeatherServer **_ServerPtr);

#endif //__WeatherServer_h_
