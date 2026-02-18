#define _POSIX_C_SOURCE 200809L

#include "Utils.h"

uint64_t SystemMonotonicMS(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

// Helper function to extract query parameter value.
// Skips the '?' and '<param>='
char *Get_QueryParam(const char *_Url, const char *_Param)
{
    char *query = strstr(_Url, "?");
    if (!query)
        return NULL;

    query++; // Skip the '?'

    char paramPrefix[32];
    snprintf(paramPrefix, sizeof(paramPrefix), "%s=", _Param);

    char *paramStart = strstr(query, paramPrefix);
    if (!paramStart)
        return NULL;

    paramStart += strlen(paramPrefix);

    // Find end of parameter (& or end of string)
    char *paramEnd = strchr(paramStart, '&');
    if (!paramEnd)
        paramEnd = paramStart + strlen(paramStart);

    // Allocate and copy the parameter value
    size_t paramLen = paramEnd - paramStart;
    char *value = (char *)malloc(paramLen + 1);
    if (!value)
        return NULL;

    strncpy(value, paramStart, paramLen);
    value[paramLen] = '\0';

    return value;
}

// Helper function to convert string to double
double Str_ToDouble(const char *_Str)
{
    if (!_Str)
        return 0.0;
    return atof(_Str);
}

// Validate latitude: must be between -90 and +90
bool Validate_Latitude(const char *_LatStr)
{
    if (!_LatStr)
        return false;

    // Length restriction
    size_t len = strlen(_LatStr);
    if (len != 8)
        return false;

    char *endPtr;
    double lat = strtod(_LatStr, &endPtr);

    // Check that the entire string was parsed
    if (*endPtr != '\0')
        return false;

    // Check valid range
    return (lat >= -90.0 && lat <= 90.0);
}

// Validate longitude: must be between -180 and +180
bool Validate_Longitude(const char *_LonStr)
{
    if (!_LonStr)
        return false;

    // Length restriction
    size_t len = strlen(_LonStr);
    if (len != 8)
        return false;

    char *endPtr;
    double lon = strtod(_LonStr, &endPtr);

    // Check that the entire string was parsed
    if (*endPtr != '\0')
        return false;

    // Check valid range
    return (lon >= -180.0 && lon <= 180.0);
}

// Validate city name: max 100 characters, only letters, digits, spaces and certain special characters
bool Validate_CityName(const char *_City)
{
    if (!_City)
        return false;

    size_t len = strlen(_City);
    if (len < 1 || len > 100)
        return false;

    for (size_t i = 0; i < len; i++)
    {
        unsigned char c = _City[i];

        // Allow ASCII
        if (isalnum(c) || c == ' ' || c == '-' || c == '.' || c == ',' || c == '\'')
            continue;

        // Allow UTF-8 Swedish characters (two byte)
        if (c == 0xC3 && i + 1 < len)
        {
            unsigned char next = _City[i + 1];
            if (next == 0xA5 || next == 0x85 || // å Å
                next == 0xA4 || next == 0x84 || // ä Ä
                next == 0xB6 || next == 0x96)   // ö Ö
            {
                i++; // Skip ahead once because åäö is 2 bytes
                continue;
            }
        }

        return false; // Unallowed character
    }

    return true;
}

// URL-decode function (for percent-encoding)
char *Url_Decode(const char *_Src)
{
    if (!_Src)
        return NULL;

    size_t srcLen = strlen(_Src);
    char *decoded = malloc(srcLen + 1); // User must free
    if (!decoded)
        return NULL;

    size_t j = 0;
    for (size_t i = 0; i < srcLen; i++)
    {
        if (_Src[i] == '%' && i + 2 < srcLen)
        {
            // Convert hex to character
            int hexVal;
            if (sscanf(_Src + i + 1, "%2x", &hexVal) == 1)
            {
                decoded[j++] = (char)hexVal;
                i += 2;
            }
            else
            {
                decoded[j++] = _Src[i];
            }
        }
        else if (_Src[i] == '+')
        {
            // '+' represents spaces in URLs
            decoded[j++] = ' ';
        }
        else
        {
            decoded[j++] = _Src[i];
        }
    }
    decoded[j] = '\0';

    return decoded;
}
// Check if URL matches a specific path
int Compare_Url(const char *_Url, const char *_Path)
{
    if (_Url == NULL || _Path == NULL)
    {
        return 0;
    }

    size_t pathLen = strlen(_Path);

    // URL must start with path
    if (strncmp(_Url, _Path, pathLen) != 0)
    {
        return 0;
    }

    // After path must be end of string, '?' or other separator
    char nextChar = _Url[pathLen];
    return (nextChar == '\0' || nextChar == '?' || nextChar == '#');
}

char *Replace_SwedishChars(char *_Src)
{
    size_t len = strlen(_Src);
    char *out = malloc(len + 1);
    if (!out)
        return NULL;

    size_t j = 0;
    for (size_t i = 0; i < len; i++)
    {
        unsigned char c = _Src[i];

        // Swedish characters ÅÄÖ in UTF-8 start with C3
        if (c == 0xC3 && i + 1 < len)
        {
            unsigned char next = _Src[i + 1];

            switch (next)
            {
            case 0xA5:
                out[j++] = 'a';
                break; // å
            case 0x85:
                out[j++] = 'A';
                break; // Å
            case 0xA4:
                out[j++] = 'a';
                break; // ä
            case 0x84:
                out[j++] = 'A';
                break; // Ä
            case 0xB6:
                out[j++] = 'o';
                break; // ö
            case 0x96:
                out[j++] = 'O';
                break; // Ö
            default:
                out[j++] = c;
                break;
            }

            i++; // skip second byte
        }
        else
        {
            out[j++] = _Src[i];
        }
    }

    free(_Src);
    out[j] = '\0';
    return out;
}
