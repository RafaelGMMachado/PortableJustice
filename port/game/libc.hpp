#pragma once
#include <cstdint>

extern "C" {
void FUN_00377160(void* base, uint32_t count, uint32_t size, int (*compare)(const void*, const void*));  // qsort
void* FUN_00374bec(void* memory, int value, uint32_t size);                                              // memset
}
