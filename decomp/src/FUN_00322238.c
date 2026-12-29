#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_00322238;

struct Obj__FUN_00322238;
struct VEnt { s16 delta; s16 index; V3__FUN_00322238 *(*fn)(void *); };
struct VDel { s16 delta; s16 index; void (*fn)(void *, s32); };

struct Obj__FUN_00322238 {
    struct VEnt *vt;
    char pad4[0x54];
    void *f58;
};

struct Flag__FUN_00322238 { s32 n; };
extern struct Flag__FUN_00322238 D_003F6ECC;
s32 FUN_00119690(void);
void *FUN_001a4640(void *, V3__FUN_00322238 *, f32);
void FUN_001a36b8(void *);

void SoundEntity_v23(struct Obj__FUN_00322238 *self)
{
    V3__FUN_00322238 v;

    if (D_003F6ECC.n || FUN_00119690())
        return;
    if (self->f58) {
        struct VEnt *e = &self->vt[1];
        v = *e->fn((char *)self + e->delta);
        FUN_001a36b8(FUN_001a4640(self->f58, &v, 1.0f));
    }
    if (self) {
        struct VDel *d = (struct VDel *)self->vt + 21;
        d->fn((char *)self + d->delta, 3);
    }
}
