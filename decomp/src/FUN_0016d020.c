#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
s32 FUN_0016b8c8(void *, s32);                          /* extern */
void *HUDPauseMessage_construct(s32);                            /* extern */
s32 FUN_0016c948(void *, s32);                        /* extern */
s32 FUN_00170650(s32, void *);                        /* extern */
s32 FUN_0017c778(s32);                                /* extern */
extern s32 D_003F7AE0;

void *hud_pause_message_show(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = HUDPauseMessage_construct(FUN_0017c778(0xDEC));
    FUN_0016c948(temp_v0, arg0);
    FUN_0016b8c8(temp_v0, arg1);
    temp_v0_2 = (*(void * *)((char *)temp_v0 + 0x64C));
    ((struct VEnt *)temp_v0_2)[7].fn((char *)temp_v0 + ((struct VEnt *)temp_v0_2)[7].delta, arg2);
    FUN_00170650(D_003F7AE0, temp_v0);
    return temp_v0;
}