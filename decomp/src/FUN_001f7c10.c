#include "../include/function_names.h"
#include "../include/common.h"

typedef struct O1f7c10 {
    s32 f0;
    s32 f4;
    s16 f8;
    char padA[2];
    f32 fC;
    char pad10[0x134 - 0x10];
    s32 h134;
    s32 f138;
    s32 f13C;
} O1f7c10;

extern s32 handle_set(void *, s32);
extern s32 lump_get_entry(s32, s32, s32);
extern void FUN_001f7ca8(void *);

void FUN_001f7c10(O1f7c10 *o, s32 h, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    o->f0 = a6;
    o->f4 = a5;
    o->f8 = a7;
    o->fC = 1.0f;
    handle_set(&o->h134, h);
    o->f138 = lump_get_entry(a2, a3, 1);
    o->f13C = lump_get_entry(a2, a4, 1);
    FUN_001f7ca8(o);
}
