#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_002b0758;
struct VEnt { s16 delta; s16 index; V3__FUN_002b0758 *(*fn)(void *); };

struct Obj__FUN_002b0758 {
    struct VEnt *vt;
    char pad4[0x94];
    s32 f98;
    s32 f9c;
    s32 fa0;
};

extern char D_003E59C8[];
extern char D_003E59E8[];
void FUN_001a4038(s32);
void *lump_get_entry(char *, char *, s32);
void FUN_001a4640(void *, V3__FUN_002b0758 *, f32);

void LaserTrap_v34(struct Obj__FUN_002b0758 *self, s32 flag)
{
    V3__FUN_002b0758 v;
    void *h;
    struct VEnt *e;

    if (flag) {
        self->f98 = 1;
        return;
    }
    FUN_001a4038(self->f9c);
    self->fa0 = 0;
    self->f9c = -1;
    h = lump_get_entry(D_003E59C8, D_003E59E8, 1);
    e = &self->vt[1];
    v = *e->fn((char *)self + e->delta);
    FUN_001a4640(h, &v, 1.0f);
    self->f98 = 0;
}
