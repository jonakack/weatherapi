// ============================================================================
// HTTPServerConnection.h
// ============================================================================
//
// HTTP server connection handler with state machine-based request processing.
// Manages individual HTTP connections from request receipt to response delivery.
//
// State Machine Flow:
// 1. ReceiveRequest - Accumulate incoming HTTP request data
// 2. ProcessRequest - Parse HTTP method and URL
// 3. WaitingCallback - Invoke user callback for request handling
// 4. SendResponse - Transmit response to client
// 5. Close - Clean up connection
//
// Features:
// - Non-blocking I/O with state machine
// - Dynamic buffer management
// - Callback system for request handling
// - Integrated with TaskScheduler for async operations
//
// ============================================================================

#ifndef __HTTPServerConnection_h_
#define __HTTPServerConnection_h_

#include "TaskScheduler.h"
#include "TCPClient.h"
#include <stddef.h>

typedef int (*HTTPServerConnection_OnRequest)(void *_Context);

typedef enum
{
	HTTPServerConnectionState_ReceiveRequest,
	HTTPServerConnectionState_ProcessRequest,
	HTTPServerConnectionState_WaitingCallback,
	HTTPServerConnectionState_SendResponse,
	HTTPServerConnectionState_Close
} HTTPServerConnectionState;

typedef struct
{
	TCPClient tcpClient;

	void *context;
	HTTPServerConnection_OnRequest onRequest;
	char *method;
	char *url;
	char *requestString;
	char *raw_request;
	int requestReceived;

	// State machine fields
	HTTPServerConnectionState state;
	char *receiveBuffer;
	size_t receiveBufferSize;
	size_t receiveBufferCapacity;
	char *responseBuffer;
	size_t responseLength;
	size_t bytesSent;
	int callbackInvoked;

	Task *task;
	TaskScheduler *scheduler; // Reference to task scheduler

} HTTPServerConnection;

// Initialize HTTP server connection with existing struct
//
// Params:
//   _Connection - Pre-allocated HTTPServerConnection struct
//   _Scheduler  - Task scheduler for async operations
//   _FD         - File descriptor for the TCP connection
// Returns: 0 on success, -1 on failure
int HTTPServerConnection_Initiate(HTTPServerConnection *_Connection, TaskScheduler *_Scheduler, int _FD);

// Initialize HTTP server connection with pointer allocation
//
// Params:
//   _FD            - File descriptor for the TCP connection
//   _Scheduler     - Task scheduler for async operations
//   _ConnectionPtr - Pointer to connection pointer (will be allocated)
// Returns: 0 on success, -1 on failure
int HTTPServerConnection_InitiatePtr(int _FD, TaskScheduler *_Scheduler, HTTPServerConnection **_ConnectionPtr);

// Set request callback for this connection
//
// Params:
//   _Connection - Connection to configure
//   _Context    - User context passed to callback
//   _OnRequest  - Callback invoked when request is received
void HTTPServerConnection_SetCallback(HTTPServerConnection *_Connection, void *_Context, HTTPServerConnection_OnRequest _OnRequest);

// Set response data to send to client
//
// Params:
//   _Connection - Connection to send response on
//   _Response   - Response data buffer
//   _Length     - Length of response in bytes
void HTTPServerConnection_SetResponse(HTTPServerConnection *_Connection, const char *_Response, size_t _Length);

// Task work function called by scheduler
//
// Internal function that drives the connection state machine.
//
// Params:
//   _Context - HTTPServerConnection pointer cast to void*
//   _MonTime - Monotonic timestamp for timing operations
void HTTPServerConnection_TaskWork(void *_Context, uint64_t _MonTime);

// Dispose of HTTP server connection
//
// Params:
//   _Connection - Connection to dispose
void HTTPServerConnection_Dispose(HTTPServerConnection *_Connection);

// Dispose of HTTP server connection with pointer cleanup
//
// Params:
//   _ConnectionPtr - Pointer to connection pointer (will be set to NULL)
void HTTPServerConnection_DisposePtr(HTTPServerConnection **_ConnectionPtr);

// Echo the received request back to client (for debugging)
//
// Params:
//   _Connection - Connection to echo request on
void HTTPServerConnection_EchoRequest(HTTPServerConnection *_Connection);

#endif //__HTTPServerConnection_h_
