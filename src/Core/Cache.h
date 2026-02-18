// ============================================================================
// Cache.h
// ============================================================================
//
// File-based caching system with TTL support for weather data.
// Provides cache validation and automatic directory creation.
//
// ============================================================================
#ifndef CACHE_H
#define CACHE_H

// Return codes for cache operations
#define ERROR 1
#define OK 0
#define UP_TO_DATE 0
#define OUT_OF_DATE -1
#define DOES_NOT_EXIST -2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <time.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MKDIR(path) mkdir(path, 0777)
#endif

// Configuration for cache behavior
typedef struct
{
    const char *basePath;  // Base directory for cache files
    int ttlSeconds;        // Time-to-live in seconds
} CacheConfig;

// Check if cached data exists and is still valid
// Returns: UP_TO_DATE, OUT_OF_DATE, DOES_NOT_EXIST, or ERROR
int Cache_Check(const char *_CacheKey, const CacheConfig *_Config);

// Save data to cache with the given key
// Returns: OK on success, ERROR on failure
int Cache_Save(const char *_CacheKey, const char *_Data, const CacheConfig *_Config);

// Load data from cache
// Returns: Allocated string with cached data (caller must free), or NULL on failure
char *Cache_Load(const char *_CacheKey, const CacheConfig *_Config);

// Helper function to construct full file path
void Cache_BuildPath(char *_Buffer, size_t _BufferSize, const char *_CacheKey, const CacheConfig *_Config);

#endif // CACHE_H