/* FUN_002a7670: desenha marcas entre um ponto a frente e outro atras do dono, em
 * quatro alturas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj {
    VEnt *vt;      /* 0x00 */
    s16 angle;     /* 0x04 */
    char pad6[0x12];
    f32 reach;     /* 0x18 */
    char pad1C[0x40];
    s32 state;     /* 0x5C */
} Obj;
typedef struct Self {
    Obj *owner;    /* 0x00 */
    char pad4[0x30];
    f32 alpha;     /* 0x34 */
} Self;

extern struct { u32 v; } D_003F7278;
extern s32 D_003FAC0C;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void face_sprite_add(V3 *v, f32 f10, f32 scale, s32 b14, s32 b15, s32 b16, s32 x, s32 i18, s32 h1C,
                         s32 h1E);

static inline u32 rnd(void) {
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

static inline V3 *vpos(Obj *o) {
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vheight(Obj *o) {
    VEnt *e = &o->vt[7];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k) {
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void forward(V3 *r, Obj *o) {
    f32 c = FUN_00142d50(o->angle);

    v3_set(r, c, -FUN_00142c98(o->angle), 0.0f);
}

static inline s32 is_off(Obj *o) {
    return o->state == 2;
}

void PlasmaForceFieldEffect_v3(Self *self) {
    V3 a;
    V3 b;
    V3 off;
    V3 front;
    V3 back;
    V3 d;
    s32 alpha;
    f32 step;
    f32 t;
    s32 i;

    if (is_off(self->owner)) {
        return;
    }
    if (self->owner->state == 1 && (s32)(rnd() % 100) < 75) {
        return;
    }
    a = *vpos(self->owner);
    b = *vpos(self->owner);
    forward(&front, self->owner);
    v3_scale(&off, &front, self->owner->reach);
    v3_add(&a, &a, &off);
    forward(&back, self->owner);
    v3_scale(&off, &back, self->owner->reach);
    v3_sub(&b, &b, &off);
    a.z += vheight(self->owner);
    b.z += vheight(self->owner);
    alpha = (s32)(self->alpha * 128.0f);
    step = vheight(self->owner) * 0.25f;
    for (i = 0; i < 4; i++) {
        t = 0.0f;
        do {
            v3_sub(&d, &b, &a);
            v3_scale(&front, &d, t);
            v3_add(&off, &a, &front);
            face_sprite_add(&off, 20.0f, 25000.0f, 0x96, 0x32, 0xC8, alpha, D_003FAC0C, 0, 6);
            t += 0.05f;
        } while (t < 1.0f);
        a.z -= step;
        b.z -= step;
    }
}
