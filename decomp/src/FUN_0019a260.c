#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003D2440[]; /* deduzido */
int FUN_0019a030(void);
void FUN_0019a118(void);
void FUN_0019a470(int);
void *FUN_00296300(void);
void debug_print(int a0, void *a1);
s32 message_queue_add(void *, s32, s8 *, s32 *, s32, s32);               /* extern */
extern char D_003D2428[];
extern s32 D_003D2458[];
extern s32 D_003F8608;

void save_checkpoint(s32 arg0) {
    debug_print(0x8000, D_003D2428);
    if (!(D_003F8608 & 0x10)) {
        if (FUN_0019a030() >= 0) {
            message_queue_add(FUN_00296300(), 0, D_003D2440, D_003D2458, 2, -1);
        }
        D_003F8608 |= 0x10;
    }
    FUN_0019a470(0);
    if (arg0 != 0) {
        FUN_0019a118();
    }
}
