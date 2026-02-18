// ============================================================================
// TCPClient.h
// ============================================================================
//
// Non-blocking TCP client for network communications.
// Supports connection establishment, data transfer, and graceful shutdown.
//
// ============================================================================
#ifndef __TCPClient_h_
#define __TCPClient_h_

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <fcntl.h>

// TCP client structure
typedef struct TCPClient
{
    int fd;  // Socket file descriptor

} TCPClient;

// Initialize TCP client with optional existing file descriptor
// Pass -1 for _FD to create new socket
// Returns: 0 on success, -1 on failure
int TCPClient_Initiate(TCPClient *_Client, int _FD);

// Connect to remote host
// Returns: 0 on success, -1 on failure
int TCPClient_Connect(TCPClient *_Client, const char *_Host, const char *_Port);

// Write data to socket (non-blocking)
// Returns: number of bytes written, 0 on connection close, -1 on error
int TCPClient_Write(TCPClient *_Client, const uint8_t *_Buffer, int _Length);

// Read data from socket (non-blocking)
// Returns: number of bytes read, 0 on connection close, -1 on error
int TCPClient_Read(TCPClient *_Client, uint8_t *_Buffer, int _Length);

// Close the connection
void TCPClient_Disconnect(TCPClient *_Client);

// Cleanup client resources
void TCPClient_Dispose(TCPClient *_Client);

#endif // __TCPClient_h_