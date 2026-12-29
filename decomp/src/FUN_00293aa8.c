#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s16 delta;
    s16 pad;
    V3 *(*fn)(void *);
} VEnt;

typedef struct {
    VEnt *vt;
} Actor;

typedef struct {
    u8 pad0[0x6C];
    Actor *actor;
    u8 pad70[0xB8 - 0x70];
} Player;

typedef struct {
    s32 pad0[2];
    f32 dmg;
} Info;

typedef struct {
    void *source;
    Info *info;
} Self;

extern Player D_006C2D60[];
extern void FUN_00155c80(V3 *pos, f32 scale, void *e1, void *e2, void *e3, s32 quiet);
extern s32 FUN_00163408(f32 lo, f32 hi, void *a, void *b, u32 flags, s32 unused, f32 *amt, s32 *x, V3 *dir);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void GuardianLauncherEffect_v5(Self *self, V3 *pos)
{
    V3 d;
    s32 i;

    d = *pos;
    FUN_00155c80(&d, 12.0f, 0, 0, 0, 0);
    for (i = 0; i < 2; i++) {
        Actor *a = D_006C2D60[i].actor;

        if (a != 0) {
            f32 dist2;
            f32 dz;
            f32 h = 60.0f;

            v3_sub(&d, a->vt[1].fn((char *)a + a->vt[1].delta), pos);
            dist2 = d.x * d.x + d.y * d.y;
            dz = a->vt[1].fn((char *)a + a->vt[1].delta)->z - pos->z - 10.0f;
            if (dist2 <= 8100.0f && dz <= h) {
                FUN_00163408(self->info->dmg, self->info->dmg, a, self->source, 0x10000000, 0, 0, 0, 0);
            }
        }
    }
}
