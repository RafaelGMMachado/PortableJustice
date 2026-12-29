#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 actor_get_flags(s32);                              /* extern */
s32 handle_set(s32 *, s32);                           /* extern */
s32 handle_target(s32 *);                            /* extern */
extern s32 D_003FB480;

s32 SkillCreateCreature_v3(void) {
    if (D_003FB480 != 0) {
        if (actor_get_flags(handle_target(&D_003FB480)) & 0x800000) {
            handle_set(&D_003FB480, 0);
        }
    }
    return D_003FB480 == 0;
}