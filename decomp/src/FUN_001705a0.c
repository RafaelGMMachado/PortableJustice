#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, s32); };

struct Child__FUN_001705a0 {
    char pad0[0x64C];
    struct VEnt *vt;
};
struct Elem__FUN_001705a0 {
    char pad0[4];
    struct Child__FUN_001705a0 *obj;
};
struct Obj__FUN_001705a0 {
    char pad0[4];
    u32 count;
    char pad8[0x1C];
    char *vt;
};

extern char D_003B6278[];
struct Elem__FUN_001705a0 *FUN_00386610(void *, u32);
void DArray_HUDMessageManager_msgItem_destroy(void *, s32);
void FUN_0017c7e8(void *);

void HUDMessageManager_destroy(struct Obj__FUN_001705a0 *self, s32 flags)
{
    u32 i;

    self->vt = D_003B6278;
    for (i = 0; i < self->count; i++) {
        struct Child__FUN_001705a0 *c = FUN_00386610(self, i)->obj;
        if (c)
            c->vt[1].fn((char *)c + c->vt[1].delta, 3);
    }
    DArray_HUDMessageManager_msgItem_destroy(self, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
