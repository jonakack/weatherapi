// ============================================================================
// WeatherServer.c
// ============================================================================
//
// Implementation of weather server that manages HTTP connections and
// weather request instances.
//
// ============================================================================
#include <stdlib.h>
#include "WeatherServer.h"

//-----------------Internal Functions-----------------

void WeatherServer_TaskWork(void *_Context, uint64_t _MonTime);
int WeatherServer_OnHTTPConnection(void *_Context, HTTPServerConnection *_Connection);

//----------------------------------------------------
// Initialize weather server with existing struct//
// Sets up HTTP server, instance list, and background task.
//
// Algorithm:
// 1. Store scheduler reference
// 2. Initialize HTTP server with connection callback
// 3. Initiate linked list for tracking instances
// 4. Register background task for processing instances
//
// Params:
//   _Server    - Pre-allocated WeatherServer struct
//   _Scheduler - Task scheduler for async operations
// Returns: 0 on success, -1 if scheduler is NULL

int WeatherServer_Initiate(WeatherServer *_Server, TaskScheduler *_Scheduler)
{
	if (_Scheduler == NULL)
		return -1;

	_Server->scheduler = _Scheduler;

	// Initialize HTTP server with connection callback
	HTTPServer_Initiate(&_Server->httpServer, _Scheduler, WeatherServer_OnHTTPConnection);

	// Initiate list to track active weather request instances
	_Server->instances = LinkedList_Initiate();
	// Register background task to process instances
	_Server->task = TaskScheduler_InitiateTask(_Scheduler, _Server, WeatherServer_TaskWork, TASK_PRIORITY_NORMAL);

	return 0;
}

int WeatherServer_InitiatePtr(WeatherServer **_ServerPtr, TaskScheduler *_Scheduler)
{
	if (_ServerPtr == NULL)
		return -1;

	WeatherServer *_Server = (WeatherServer *)malloc(sizeof(WeatherServer));
	if (_Server == NULL)
		return -2;

	int result = WeatherServer_Initiate(_Server, _Scheduler);
	if (result != 0)
	{
		// Cleanup on initialization failure
		free(_Server);
		return result;
	}

	*(_ServerPtr) = _Server;

	return 0;
}

int WeatherServer_OnHTTPConnection(void *_Context, HTTPServerConnection *_Connection)
{
	WeatherServer *_Server = (WeatherServer *)_Context;
	// Initiate new instance to handle this connection's weather request
	WeatherServerInstance *instance = NULL;
	int result = WeatherServerInstance_InitiatePtr(_Connection, &instance);
	if (result != 0)
	{
		printf("WeatherServer_OnHTTPConnection: Failed to initiate instance\n");
		return -1;
	}

	LinkedList_Append(_Server->instances, instance);

	return 0;
}

void WeatherServer_TaskWork(void *_Context, uint64_t _MonTime)
{
	WeatherServer *_Server = (WeatherServer *)_Context;

	// Process all instances
	LinkedList_Foreach(_Server->instances, node)
	{
		WeatherServerInstance *instance = (WeatherServerInstance *)node->item;
		WeatherServerInstance_Work(instance, _MonTime);
	}

	// Remove completed instances
	Node *current = _Server->instances->head;

	while (current != NULL)
	{
		WeatherServerInstance *instance = (WeatherServerInstance *)current->item;
		Node *next = current->front; // Save next before potential removal

		if (instance->completed)
		{
			// printf("WeatherServer: Removing completed instance\n");
			LinkedList_Remove(_Server->instances, current, (void (*)(void *))WeatherServerInstance_Dispose);
		}

		current = next;
	}
}
// Cleanup weather server resources
//
// Shuts down HTTP server and removes background task.
// Does NOT free instances list or server struct itself.
void WeatherServer_Dispose(WeatherServer *_Server)
{
	HTTPServer_Dispose(&_Server->httpServer);
	TaskScheduler_DestroyTask(_Server->scheduler, _Server->task);
}

void WeatherServer_DisposePtr(WeatherServer **_ServerPtr)
{
	if (_ServerPtr == NULL || *(_ServerPtr) == NULL)
		return;

	WeatherServer_Dispose(*(_ServerPtr));
	// Free the server struct itself
	free(*(_ServerPtr));
	// Set pointer to NULL to prevent dangling reference
	*(_ServerPtr) = NULL;
}