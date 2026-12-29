#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
asm(".extern D_003F8548, 4");
asm(".extern D_003F854C, 4");
asm(".extern D_003F8550, 4");
asm(".extern D_003F8558, 4");
asm(".extern D_003F8560, 4");
asm(".extern D_003F8598, 4");
asm(".extern D_003FB154, 4");
typedef struct Ent { char *name; s32 pad[8]; s32 flags; s32 pad2[5]; } Ent;
typedef struct List { s32 count; s32 pad[8]; Ent *items; } List;
extern f32 D_003F8548;
extern f32 D_003F854C;
extern f32 D_003F8560;
s32 lib_memset(void *, s32, s32);
extern List *D_003F7368;
extern s32 D_003F8550;
extern s32 D_003F8558;
extern s32 D_003F8598;
extern s32 D_003FAA60;
extern s32 D_003FB154;

static inline void clr(Ent *e) {
    if (e->flags & 0x80) {
        lib_memset(e->name + 0x10, 0xFF, 0x80);
    }
}

void FUN_001b9188(s32 arg0) {
    s32 i;
    List *l;

    D_003F8598 = arg0;
    D_003F8560 = 0.0046875f;
    D_003F8548 = 41.0f;
    D_003F854C = 10.0f;
    D_003F8550 = 4;
    D_003F8558 = 0x66;
    D_003FB154 = 0x6D6B5F;
    if (D_003FAA60 & 8) {
        l = D_003F7368;
        i = 0;
        if (l->count > 0) {
            do {
                clr(&l->items[i]);
                i++;
                l = D_003F7368;
            } while (i < l->count);
        }
    }
}
