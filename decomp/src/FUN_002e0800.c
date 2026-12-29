#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64_ __attribute__((mode(DI)));

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s16 delta;
    s16 pad;
    V3 *(*fn)(void *);
} VEnt;

typedef struct {
    VEnt *vt;
    u8 pad4[0x488 - sizeof(VEnt *)];
    s32 phase;
    u8 pad48C[0x49C - 0x48C];
    s32 busy;
    u8 pad4A0[0x4A8 - 0x4A0];
    s32 hit;
} Target;

typedef struct {
    VEnt *vt;
    u8 pad4[0x180 - sizeof(VEnt *)];
    s32 time;
    s32 done;
} Obj;

extern Target *D_003F9AB0;
extern f32 D_003FBC68;
extern f32 sqrtf(f32);
extern s64_ actor_get_flags(void *actor);

#define VSELF(o, i) ((char *)(o) + (o)->vt[i].delta)

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void FUN_002e0800(Obj *self)
{
    V3 d;
    V3 *a;
    f32 dist;

    if (D_003F9AB0 == 0 || (actor_get_flags(D_003F9AB0) & 0x800000) || D_003F9AB0->busy != 0) {
        return;
    }
    switch (D_003F9AB0->phase) {
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        a = self->vt[1].fn(VSELF(self, 1));
        v3_sub(&d, a, D_003F9AB0->vt[1].fn(VSELF(D_003F9AB0, 1)));
        dist = sqrtf(d.x * d.x + d.y * d.y);
        if ((D_003FBC68 - 3.0f <= dist && dist <= D_003FBC68 + 3.0f) ||
            (dist <= D_003FBC68 && self->time >= 300)) {
            D_003F9AB0->hit = 1;
            self->done = 1;
        }
        break;
    }
}
