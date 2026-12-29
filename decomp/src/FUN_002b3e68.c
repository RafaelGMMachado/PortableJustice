#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void *(*fn)(void *); };
struct VF { s16 delta; s16 index; void (*fn)(void *, f32); };
struct Ch__FUN_002b3e68 { struct VEnt *vt; };
struct Player__FUN_002b3e68 {
    char pad0[0x6C];
    struct Ch__FUN_002b3e68 *ch;
    char pad70[0x48];
};
struct Obj__FUN_002b3e68 {
    char pad0[0x5C];
    s32 f5c;
    char pad60[0x10];
    s32 f70;
};
extern struct Player__FUN_002b3e68 D_006C2D60[2];
void FUN_001a4038(s32);

static inline struct Player__FUN_002b3e68 *PL(s32 i) { return &D_006C2D60[i]; }

void StasisField_v34(struct Obj__FUN_002b3e68 *self, s32 flag)
{
    s32 i;

    if (flag) {
        self->f5c = 1;
        return;
    }
    FUN_001a4038(self->f70);
    self->f5c = 0;
    self->f70 = -1;
    for (i = 0; i < 2; i++) {
        struct Ch__FUN_002b3e68 *c = D_006C2D60[i].ch;
        if (c) {
            void *s = c->vt[42].fn((char *)c + c->vt[42].delta);
            struct VF *e = (struct VF *)*(void **)s + 14;
            e->fn((char *)s + e->delta, 1.0f);
        }
    }
}
