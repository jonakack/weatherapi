// ============================================================================
// HTTPResponse.h
// ============================================================================
//
// HTTP response construction and delivery system.
// Provides convenient functions for creating and sending HTTP responses.
//
// Features:
// - Standard HTTP status codes (200, 400, 404, 500)
// - JSON response helpers
// - Error response formatting
//
// ============================================================================

#ifndef __HTTPResponse_h_
#define __HTTPResponse_h_

#include <stdint.h>
#include <stddef.h>
#include "HTTPServerConnection.h"

// HTTP status codes
typedef enum
{
    STATUS_OK = 200,
    STATUS_BAD_REQUEST = 400,
    STATUS_NOT_FOUND = 404,
    STATUS_INTERNAL_SERVER_ERROR = 500
} HTTPStatusCode;

// HTTP response structure
typedef struct
{
    HTTPStatusCode statusCode;
    const char *contentType;
    const char *body;
    size_t bodyLength;
} HTTPResponse;

// Initialize the response struct
//
// Params:
//   _Response    - Response struct to initialize
//   _StatusCode  - HTTP status code
//   _ContentType - MIME type of response body
//   _Body        - Response body content
//   _BodyLength  - Length of body in bytes
// Returns: 0 on success, -1 on failure
int HTTPResponse_Initiate(HTTPResponse *_Response, HTTPStatusCode _StatusCode, const char *_ContentType, const char *_Body, size_t _BodyLength);

// Set HTTP response on connection
//
// Params:
//   _Connection - HTTP connection to send response on
//   _Response   - Response to send
// Returns: 0 on success, -1 on error
int HTTPResponse_SetResponse(HTTPServerConnection *_Connection, const HTTPResponse *_Response);

// Set JSON response on connection
//
// Params:
//   _Connection - HTTP connection to send response on
//   _JsonBody   - JSON string to send as body
// Returns: 0 on success, -1 on error
int HTTPResponse_SetJsonResponse(HTTPServerConnection *_Connection, const char *_JsonBody);

// Set JSON error response on connection
//
// Params:
//   _Connection    - HTTP connection to send response on
//   _StatusCode    - HTTP error status code
//   _ErrorMessage  - Error message to include in response
// Returns: 0 on success, -1 on error
int HTTPResponse_SetErrorResponse(HTTPServerConnection *_Connection, HTTPStatusCode _StatusCode, const char *_ErrorMessage);

#endif // __HTTPResponse_h_