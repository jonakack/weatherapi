// ============================================================================
// HTTPClient.h
// ============================================================================
//
// Asynchronous HTTP client implementation using state machine pattern.
// Supports non-blocking GET requests with callback-based completion.
//
// ============================================================================
#ifndef HTTPClient_h
#define HTTPClient_h

#include <stdint.h>
#include "TaskScheduler.h"
#include "WeatherData.h"
#include "TCPClient.h"

// State machine states for HTTP request lifecycle
typedef enum
{
	HTTPClient_State_Init,       // Initial state
	HTTPClient_State_Connect,    // Establishing TCP connection
	HTTPClient_State_Transmit,   // Sending HTTP request
	HTTPClient_State_Receive,    // Receiving HTTP response
	HTTPClient_State_Close       // Cleanup and close connection
} HTTPClient_State;

typedef struct HTTPClient HTTPClient;

// HTTP client structure with state machine for async operations
struct HTTPClient
{
	void (*callback)(HTTPClient *_Client, const char *_Event);  // Completion callback
	uint8_t *buffer;                                             // Request/response buffer
	uint8_t *bufferPtr;                                          // Current position in buffer
	Task *task;                                                  // Scheduler task handle
	TaskScheduler *scheduler;                                    // Reference to task scheduler

	HTTPClient_State state;                                      // Current state
	char host[256];                                              // Target host
	char port[8];                                                // Target port
	WeatherData *weatherData;                                    // Associated weather data
	TCPClient tcpClient;                                         // Underlying TCP connection
	int bytesSent;                                               // Bytes transmitted so far
	int totalReceived;                                           // Total bytes received
};

// Initialize HTTP client
// Returns: 0 on success, -1 on failure
int HTTPClient_Initiate(HTTPClient *_Client, TaskScheduler *_Scheduler);

// Perform async GET request
// Callback will be invoked with "complete" event when done
// Returns: 0 on success, -1 on failure
int HTTPClient_GET(HTTPClient *_Client, const char *_URL, void (*callback)(HTTPClient *_Client, const char *_Event));

// Cleanup HTTP client resources
void HTTPClient_Dispose(HTTPClient *_Client);

#endif // HTTPClient_h