#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

static inline u32 read_count(void) {
    u32 v;
    EE_COUNT(v);
    return v;
}

s32 clock_read(void) {
    return read_count();
}
