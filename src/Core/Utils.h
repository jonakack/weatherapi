// ============================================================================
// utils.h
// ============================================================================
//
// Utility functions for the weather server including time handling,
// URL parsing, and input validation.
//
// ============================================================================
#ifndef __UTILS_H_
#define __UTILS_H_

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

uint64_t SystemMonotonicMS(void);

char *Get_QueryParam(const char *_Url, const char *_Param);
double Str_ToDouble(const char *_Str);

bool Validate_Latitude(const char *_LatStr);
bool Validate_Longitude(const char *_LonStr);
bool Validate_CityName(const char *_City);
char *Url_Decode(const char *_Src);
char *Replace_SwedishChars(char *_Src);
int Compare_Url(const char *_Url, const char *_Path);

#endif