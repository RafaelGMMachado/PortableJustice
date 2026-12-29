#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 actor_get_flags(s32);                              /* extern */
s32 handle_set(void *, s32);                          /* extern */
s32 handle_target(void *);                           /* extern */

s32 FUN_002a4970(void *arg0) {
    s32 var_s2;
    void *temp_s0;
    void *temp_s1;

    temp_s1 = arg0 + 0x184;
    var_s2 = 0;
    if ((*(s32 *)((char *)arg0 + 0x184)) != 0) {
        if (!(actor_get_flags(handle_target(temp_s1)) & 0x800000)) {
            var_s2 = 1;
        } else {
            goto block_4;
        }
    } else {
block_4:
        handle_set(temp_s1, 0);
    }
    temp_s0 = arg0 + 0x188;
    if ((*(s32 *)((char *)arg0 + 0x188)) != 0) {
        if (!(actor_get_flags(handle_target(temp_s0)) & 0x800000)) {
            var_s2 += 1;
        } else {
            goto block_9;
        }
    } else {
block_9:
        handle_set(temp_s0, 0);
    }
    return var_s2;
}