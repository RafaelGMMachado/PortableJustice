/* FUN_0012a588: efeito pulsante deslocado a frente e ao lado do dono, pelo angulo dele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    V3 *(*pos)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;           /* 0x0 */
    s16 angle;          /* 0x4 */
} Obj;

typedef struct Handle { void *p; } Handle;

typedef struct Self {
    s32 f0;
    Handle owner;       /* 0x4 */
    char p8[8];
    f32 side;           /* 0x10 */
    f32 ahead;          /* 0x14 */
    f32 up;             /* 0x18 */
} Self;

extern s32 D_003F736C;
extern s32 D_003FAC0C;

extern void *handle_target(Handle *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void face_sprite_add(BYREF(V3) v, f32 f10, f32 scale, s32 b14, s32 b15, s32 b16, s32 x, s32 i18, s16 h1C, s32 h1E);

static inline V3 *obj_pos(Obj *o) { return o->vt[1].pos((char *)o + o->vt[1].d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void forward(V3 *r, Obj *o) { f32 c = FUN_00142d50(o->angle); v3_set(r, c, -FUN_00142c98(o->angle), 0.0f); }
static inline void right(V3 *r, Obj *o) { f32 s = FUN_00142c98(o->angle); v3_set(r, s, FUN_00142d50(o->angle), 0.0f); }

void EffectMiniFusionBall_v1(Self *self) {
    V3 p;
    V3 off;
    V3 fwd;
    V3 rgt;
    Obj *o;
    Obj *q;

    p = *obj_pos(handle_target(&self->owner));
    p.z += self->up;
    o = handle_target(&self->owner);
    forward(&fwd, o);
    v3_scale(&off, &fwd, self->ahead);
    v3_add(&p, &p, &off);
    q = handle_target(&self->owner);
    right(&rgt, q);
    v3_scale(&off, &rgt, self->side);
    v3_add(&p, &p, &off);
    {
        s32 glow = (s32)(FUN_00142c98(D_003F736C * 750) * 30.0f) + 0x60;
        face_sprite_add(BYREF_ARG(p), 30.0f, 20000.0f, 0x32, 0x80, 0xC8, glow, D_003FAC0C, D_003F736C * 50, 7);
    }
}
