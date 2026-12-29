#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { short delta; short index; void *fn; };
typedef void (*SetFn)(void *, s32);

typedef struct Ent {
    struct VEnt *vt;       /* 0x0 */
    u8 pad4[0x4AC];
    s32 state;             /* 0x4B0 */
} Ent;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Self {
    u8 pad0[8];
    s32 f8;                /* 0x8 */
    u8 padC[0x14];
    s32 timer;             /* 0x20 */
    u8 pad24[0xC];
    Handle owner;          /* 0x30 */
    u8 pad34[0x50];
    Handle target;         /* 0x84 */
} Self;

asm(".extern D_003F9E2C, 4");
asm(".extern D_003F9E08, 4");
extern s32 D_003F9E2C;
extern s32 D_003F9E08;
extern Ent *handle_target(Handle *);
extern void FUN_003116d0(Self *, s32, s32);
extern void FUN_00311d40(Self *);

void FUN_00311e38(Self *self)
{
    if (self->timer != -1 && --self->timer == 0) {
        if (self->f8 != 0) {
            FUN_00311d40(self);
            FUN_003116d0(self, 1, 1);
        } else {
            Ent *e = handle_target(&self->target);
            ((SetFn)e->vt[34].fn)((char *)e + e->vt[34].delta, 0);
        }
        self->timer = -1;
    }
    if (D_003F9E2C >= D_003F9E08 && handle_target(&self->owner) != 0 &&
        handle_target(&self->owner)->state != 2) {
        FUN_003116d0(self, 4, 0);
        D_003F9E2C = 0;
        D_003F9E08 = 0xE10;
    }
    D_003F9E2C++;
}
