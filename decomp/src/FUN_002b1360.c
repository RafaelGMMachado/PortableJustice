#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_002b1360;
struct VEnt { s16 delta; s16 index; V3__FUN_002b1360 *(*fn)(void *); };

struct Obj__FUN_002b1360 {
    struct VEnt *vt;
    char pad4[0x94];
    s32 f98;
    char pad9c[0x14];
    s32 fb0;
    s32 fb4;
};

extern char D_003E5A08[];
extern char D_003E5A38[];
void FUN_001a4038(s32);
void *lump_get_entry(char *, char *, s32);
void FUN_001a4640(void *, V3__FUN_002b1360 *, f32);

void IceSprayTrap_v34(struct Obj__FUN_002b1360 *self, s32 flag)
{
    V3__FUN_002b1360 v;
    void *h;
    struct VEnt *e;

    if (flag) {
        self->f98 = 1;
        return;
    }
    self->f98 = 0;
    FUN_001a4038(self->fb0);
    self->fb4 = 0;
    self->fb0 = -1;
    h = lump_get_entry(D_003E5A08, D_003E5A38, 1);
    e = &self->vt[1];
    v = *e->fn((char *)self + e->delta);
    FUN_001a4640(h, &v, 1.0f);
}
