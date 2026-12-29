/* FUN_001f5868: solta uma partícula em cada osso do modelo, com deslocamento fixo e um sorteado. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { f32 lo, range; } Range;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef Obj *(*PFO)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef V3 *(*PFV)(void *);

extern struct { u32 seed; } D_003F7278;
extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern s32 FUN_00180d48(void *model);
extern void FUN_00180f88(void *model, void *bone, V3 *at, s32 yaw, s32 i, V3 *out, f32 *outY, void *f, f32 scale);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);

static inline Obj *vget(Obj *o, s32 n) { VEnt *e = &o->vt[n]; return ((PFO)e->f)((char *)o + e->d); }
static inline s32 vint(Obj *o, s32 n) { VEnt *e = &o->vt[n]; return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(Obj *o, s32 n) { VEnt *e = &o->vt[n]; return ((PFF)e->f)((char *)o + e->d); }
static inline V3 *vpos(Obj *o, s32 n) { VEnt *e = &o->vt[n]; return ((PFV)e->f)((char *)o + e->d); }

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void rnd_ball(V3 *out, V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(r, srnd(), srnd(), srnd());
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    *out = *r;
}

void FUN_001f5868(Obj *self, s32 mode, u32 color, Range *speed, V3 *ofs, f32 size)
{
    V3 pos;
    V3 vel;
    V3 t;
    f32 outY;
    s32 count;
    s32 i;

    count = FUN_00180d48(vget(vget(self, 39), 2));
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    rnd_ball(&vel, &t);
    if (speed != 0) {
        v3_scale(&vel, speed->lo + frnd() * speed->range);
    }
    for (i = 0; i < count; i++) {
        Obj *model = vget(vget(self, 39), 2);
        Obj *bone = vget(vget(vget(self, 36), 8), 11);
        s32 yaw;

        t = *vpos(self, 1);
        yaw = vint(self, 3);
        FUN_00180f88(model, bone, &t, yaw, i, &pos, &outY, 0, vflt(self, 15));
        switch (mode) {
        case 0:
            break;
        case 1:
            if (ofs != 0) {
                v3_add(&pos, &pos, ofs);
            }
            v3_add(&pos, &pos, &vel);
            break;
        }
        face_sprite_add(&pos, -12.0f, size, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, color >> 24,
                     D_003FAC0C, (s16)(D_003F736C << 6), 7);
    }
}
