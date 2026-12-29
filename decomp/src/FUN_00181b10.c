#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Entry {
    u32 key;    /* 0x00 */
    void *obj;  /* 0x04 */
    s8 layer;   /* 0x08 */
} Entry;

extern Entry D_005EAE70[];
extern u8 D_005EAD70[];
extern u8 D_003FAF70;
extern void FUN_001817f8(void *, s32);
extern void lib_qsort(void *, u32, u32, int (*)(u8 *, u8 *));
extern int func_00181AC0(u8 *, u8 *);

void FUN_00181b10(void)
{
    s32 i;

    if (D_003FAF70 != 0) {
        lib_qsort(D_005EAD70, D_003FAF70, 1, func_00181AC0);
        for (i = 0; i < D_003FAF70; ) {
            u8 n = D_005EAD70[i++];
            FUN_001817f8(D_005EAE70[n].obj, D_005EAE70[n].layer);
        }
    }
}
