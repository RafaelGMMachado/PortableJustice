#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VPos;

typedef struct Self {
    Obj base;
    char pad4[0x54];
    s16 timer;          /* 0x58 */
} Self;

extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern char D_00573538[];

extern f32 FUN_00142d50(s32 angle); /* cosseno */
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_00188cc0(Self *, V3 *);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);
extern void FUN_00182110(Self *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 *vpos(Obj *o, s32 off) {
    VPos *e = (VPos *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

/* Clarão e fagulhas de um objeto que se apaga. Nomes são hipóteses. */
void Fire_v23(Self *self)
{
    V3 vel;
    V3 pos;
    V3 center;
    s32 alpha;
    s32 i;
    f32 k;

    v3_set(&vel, 0.0f, 0.0f, 0.0f);
    k = 2.0f;
    alpha = 60;
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    if (self->timer < 20)
        alpha -= (20 - self->timer) * 3;
    else if (self->timer > 80)
        alpha = (100 - self->timer) * 3;
    center = *vpos(&self->base, 8);
    face_sprite_add(BYREF_ARG(center), 5.0f, FUN_00142d50(D_003F736C << 10) * 250.0f + 8000.0f, 0xFF, 0x96, 0, alpha, D_003FAC0C, 0, 0);
    for (i = 0; i < 1; i++) {
        FUN_00188cc0(self, &vel);
        v3_set(&vel, vel.x * k, vel.y * k, vel.z * k + 4.8f);
        FUN_00188cc0(self, &pos);
        pos.x *= 2.0f;
        pos.y *= 2.0f;
        pos.z *= 2.0f;
        if (pos.z < 0.0f)
            pos.z = -pos.z;
        pos.x += vpos(&self->base, 8)->x;
        pos.y += vpos(&self->base, 8)->y;
        pos.z += vpos(&self->base, 8)->z;
        particle_add(D_00573538, &pos, &vel, 0.0f);
    }
    if (--self->timer <= 0)
        FUN_00182110(self);
}
