#include "../../decomp/include/function_names.h"
#pragma once
#include <cstdint>

extern "C" {
void lib_qsort(void* base, uint32_t count, uint32_t size, int (*compare)(const void*, const void*));  // qsort
void* lib_memset(void* memory, int value, uint32_t size);                                              // memset
char* lib_strcpy(char* to, const char* from);                                                          // strcpy
int lib_sprintf(char* to, const char* form, ...);                                                       // sprintf
int lib_strcasecmp(const char* a, const char* b);                                                          // stricmp
int lib_strncmp(const char* a, const char* b, uint32_t size);                                           // strncmp
char* lib_strncpy(char* to, const char* from, uint32_t size);                                           // strncpy
char* lib_strcat(char* to, const char* from);                                                          // strcat
char* lib_strncat(char* to, const char* from, uint32_t size);                                           // strncat
char* lib_strstr(const char* text, const char* part);                                                  // strstr
int lib_atoi(const char* text);                                                                      // atoi
float lib_atoff(const char* text);                                                                    // atoff
}
