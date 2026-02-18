// ============================================================================
// HTTPServer.h
// ============================================================================
//
// HTTP server built on top of TCPServer with connection management.
// Handles incoming HTTP connections and delegates to connection handlers.
//
// Architecture:
// - Uses TCPServer for low-level connection handling
// - Creates HTTPServerConnection for each incoming connection
// - Provides callback system for custom request handling
// - Runs as background task in TaskScheduler
//
// ============================================================================

#ifndef __HTTPServer_h_
#define __HTTPServer_h_

#include "TaskScheduler.h"
#include "HTTPServerConnection.h"
#include "TCPServer.h"

// Default port if not defined at compile time
#ifndef HTTP_SERVER_PORT
#define HTTP_SERVER_PORT "8080"
#endif

typedef int (*HTTPServer_OnConnection)(void *_Context, HTTPServerConnection *_Connection);

typedef struct
{
	HTTPServer_OnConnection onConnection;

	TCPServer tcpServer;
	Task *task;
	TaskScheduler *scheduler; // Reference to task scheduler

} HTTPServer;

// Initialize HTTP server with existing struct
//
// Params:
//   _Server       - Pre-allocated HTTPServer struct
//   _Scheduler    - Task scheduler for async operations
//   _OnConnection - Callback invoked for each new connection
// Returns: 0 on success, -1 on failure
int HTTPServer_Initiate(HTTPServer *_Server, TaskScheduler *_Scheduler, HTTPServer_OnConnection _OnConnection);

// Initialize HTTP server with pointer allocation
//
// Params:
//   _OnConnection - Callback invoked for each new connection
//   _Scheduler    - Task scheduler for async operations
//   _ServerPtr    - Pointer to server pointer (will be allocated)
// Returns: 0 on success, -1 on failure
int HTTPServer_InitiatePtr(HTTPServer_OnConnection _OnConnection, TaskScheduler *_Scheduler, HTTPServer **_ServerPtr);

// Dispose of HTTP server
//
// Params:
//   _Server - Server to dispose
void HTTPServer_Dispose(HTTPServer *_Server);

// Dispose of HTTP server with pointer cleanup
//
// Params:
//   _ServerPtr - Pointer to server pointer (will be set to NULL)
void HTTPServer_DisposePtr(HTTPServer **_ServerPtr);

#endif //__HTTPServer_h_
