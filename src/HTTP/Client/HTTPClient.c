#include "HTTPClient.h"
#include "TCPClient.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// ---------------------------------- Templates --------------------------------------------
//
// https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f&current_weather=true
// https://geocoding-api.open-meteo.com/v1/search?name=%s
//
// -----------------------------------------------------------------------------------------

void HTTPClient_Work(void *_Context, uint64_t _MonTime)
{
    HTTPClient *client = (HTTPClient *)_Context;

    switch (client->state)
    {
    case HTTPClient_State_Init:
        // Initialize TCP connection
        client->state = HTTPClient_State_Connect;
        break;

    case HTTPClient_State_Connect:
        printf("HTTPClient: Attempting to connect to %s:%s\n", client->host, client->port);
        TCPClient_Initiate(&client->tcpClient, -1);
        if (TCPClient_Connect(&client->tcpClient, client->host, client->port) == 0)
        {
            // printf("HTTPClient: Connected successfully\n");
            client->state = HTTPClient_State_Transmit;
            client->bytesSent = 0;
        }
        else
        {
            printf("HTTPClient: Connection failed, retrying...\n");
        }
        break;

    case HTTPClient_State_Transmit:
        // printf("HTTPClient: Sending request...\n");
        int requestLen = strlen((char *)client->buffer);
        int sent = TCPClient_Write(&client->tcpClient, client->buffer + client->bytesSent,
                                   requestLen - client->bytesSent);

        if (sent > 0)
        {
            client->bytesSent += sent;
            // printf("HTTPClient: Sent %d bytes (%d/%d total)\n", sent, client->bytesSent, requestLen);

            if (client->bytesSent >= requestLen)
            {
                // printf("HTTPClient: Request sent completely\n");
                client->state = HTTPClient_State_Receive;
                // Reset buffer for receiving
                memset(client->buffer, 0, 4096);
                client->bufferPtr = client->buffer;
                client->totalReceived = 0;
            }
            // If sent < requestLen, stay in transmit state to send more
        }
        else if (sent == 0)
        {
            printf("HTTPClient: Send returned 0, connection may be closed\n");
            client->state = HTTPClient_State_Close;
        }
        else
        {
            // sent < 0 - could be EAGAIN/EWOULDBLOCK or real error
            // For now, just continue trying - don't treat as error immediately
            // printf("HTTPClient: Send would block, trying again...\n");
        }
        break;

    case HTTPClient_State_Receive:
        int availableSpace = 4095 - client->totalReceived; // Leave space for null terminator

        if (availableSpace > 0)
        {
            int received = TCPClient_Read(&client->tcpClient, client->buffer + client->totalReceived, availableSpace);

            if (received > 0)
            {
                client->totalReceived += received;
                // printf("HTTPClient: Received %d bytes (total: %d)\n", received, client->totalReceived);
                // Continue reading
            }
            else if (received == 0)
            {
                // Connection closed by server
                printf("HTTPClient: Server closed connection, response complete (%d bytes)\n", client->totalReceived);
                client->buffer[client->totalReceived] = '\0';
                client->state = HTTPClient_State_Close;

                // Call callback when done
                if (client->callback)
                {
                    client->callback(client, "complete");
                }
            }
            else
            {
                // received < 0 - could be EAGAIN/EWOULDBLOCK (no data yet) or real error
                // For now, just continue trying - don't treat as error immediately
                // printf("HTTPClient: No data available yet, continuing...\n");
            }
        }
        else
        {
            printf("HTTPClient: Buffer full (%d bytes)\n", client->totalReceived);
            client->buffer[4095] = '\0';
            client->state = HTTPClient_State_Close;

            // Call callback when done
            if (client->callback)
            {
                client->callback(client, "complete");
            }
        }
        break;

    case HTTPClient_State_Close:
        printf("HTTPClient: Closing connection\n");
        TCPClient_Disconnect(&client->tcpClient);
        TaskScheduler_DestroyTask(client->scheduler, client->task);
        client->task = NULL;
        break;
    }
}

int HTTPClient_Initiate(HTTPClient *_Client, TaskScheduler *_Scheduler)
{
    if (_Scheduler == NULL)
        return -1;

    memset(_Client, 0, sizeof(HTTPClient));

    _Client->scheduler = _Scheduler;
    _Client->buffer = NULL;
    _Client->task = NULL;
    _Client->state = HTTPClient_State_Init;
    _Client->bytesSent = 0;
    _Client->totalReceived = 0;

    return 0;
}

int HTTPClient_GET(HTTPClient *_Client, const char *_URL, void (*callback)(HTTPClient *_Client, const char *_Event))
{
    _Client->buffer = malloc(4096);
    if (_Client->buffer == NULL)
        return -1;

    _Client->callback = callback;

    snprintf((char *)_Client->buffer, 4096, "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n",
             _URL, _Client->host);

    _Client->bufferPtr = _Client->buffer;
    _Client->state = HTTPClient_State_Init;
    _Client->bytesSent = 0;
    _Client->totalReceived = 0;

    printf("HTTPClient: Starting request: %s\n", (char *)_Client->buffer);

    _Client->task = TaskScheduler_InitiateTask(_Client->scheduler, _Client, HTTPClient_Work, TASK_PRIORITY_NORMAL);

    return 0;
}

void HTTPClient_Dispose(HTTPClient *_Client)
{
    if (_Client->task != NULL)
        TaskScheduler_DestroyTask(_Client->scheduler, _Client->task);

    if (_Client->buffer != NULL)
        free(_Client->buffer);

    TCPClient_Disconnect(&_Client->tcpClient);
    memset(_Client, 0, sizeof(HTTPClient));
}