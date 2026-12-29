#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

s32 StandardAction_v11(void *arg0)
{
    register s32 result asm("$5") = 0;

    u8 flag;
    u8 state;

    flag = *((u8 *)arg0 + 0x2C);
    state = *((u8 *)arg0 + 0x18);

    if (flag == 0) {
        if (state < 3U) {
            register u32 mask_reg asm("$2");

            mask_reg = *(volatile u32 *)((u8 *)arg0 + 0x34);

            __asm__ volatile (
                ""
                : "+r"(mask_reg)
            );

            mask_reg &= 0x23C;

            result = (mask_reg == 0);
        }
    }

    return result;
}
