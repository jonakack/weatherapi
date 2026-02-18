// ============================================================================
// TCPServer.h
// ============================================================================
//
// Generic TCP server that listens for incoming connections and handles them
// asynchronously using a task scheduler.
//
// Architecture:
// - Non-blocking socket operations
// - Callback-based connection acceptance
// - Integrates with TaskScheduler for async I/O
//
// ============================================================================

#ifndef __TCPServer_h_
#define __TCPServer_h_

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include "TaskScheduler.h"

#define MAX_CLIENTS 1000

typedef int (*TCPServer_OnAccept)(int client_fd, void *context);

typedef struct
{
	int listenFd;

	TCPServer_OnAccept onAccept;
	void *context;

	Task *task;
	TaskScheduler *scheduler;

} TCPServer;

// Initialize TCP server with existing struct
//
// Sets up listening socket on specified port and registers accept task.
//
// Params:
//   _Server    - Pre-allocated TCPServer struct
//   _Scheduler - Task scheduler for async operations
//   _Port      - Port number to listen on
//   _OnAccept  - Callback function when client connects
//   _Context   - User context passed to callback
// Returns: 0 on success, -1 on error
int TCPServer_Initiate(TCPServer *_Server, TaskScheduler *_Scheduler, const char *_Port, TCPServer_OnAccept _OnAccept, void *_Context);
int TCPServer_InitiatePtr(const char *_Port, TaskScheduler *_Scheduler, TCPServer_OnAccept _OnAccept, void *_Context, TCPServer **_ServerPtr);

void TCPServer_Dispose(TCPServer *_Server);
void TCPServer_DisposePtr(TCPServer **_ServerPtr);

// Set socket to non-blocking mode
//
// Params:
//   fd - File descriptor to configure
// Returns: 0 on success, -1 on error
static inline int TCPServer_Nonblocking(int fd)
{
	int flags = fcntl(fd, F_GETFL, 0);
	if (flags < 0)
		return -1;

	return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

#endif //__TCPServer_h_
