/* FUN_0013cb18: desenha uma malha de particulas entre quatro pontos presos a um objeto (dois feixes de
 * curvas de Hermite, 21 + 20 passos). Quanto mais perto um dos herois, menor o espacamento. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 pad; void *(*f)(); } VE;
typedef struct Obj { VE *vt; } Obj;
struct Q;

typedef struct {
    s32 f00;
    struct Q *ref;              /* 0x04 */
    s32 f08;
    s32 dirty;                  /* 0x0C: tangentes por recalcular */
    f32 step;                   /* 0x10 */
    V3 du;                      /* 0x14 */
    V3 dv;                      /* 0x20 */
    V3 p[4];                    /* 0x2C */
    V3 t[4];                    /* 0x5C */
} Self;

struct Hero { u8 pad[0x6C]; void *obj; void *model; u8 pad74[0xB8 - 0x74]; };

extern s32 D_003F786C;
extern struct Hero D_006C2D60[];
extern u32 D_003F7278;
extern char D_004D5628[];

extern void particle_add(void *, V3 *, V3 *, f32);
extern void *handle_target(struct Q **);
extern void FUN_00259790(void *, u32, V3 *, V3 *);
extern f32 sqrtf(f32);

static inline V3 *v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; return v; }
static inline V3 *v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); return r; }
static inline V3 *v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); return r; }
static inline V3 *v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); return r; }
static inline void v3_acc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

static inline V3 *get_pos(void *o) {
    VE *e = &((Obj *)o)->vt[1];
    return (V3 *)e->f((char *)o + e->d);
}

static inline f32 dist_xy(V3 *a, V3 *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    return sqrtf(dx * dx + dy * dy);
}

static inline s32 rnd_n(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

void EffectConsoleScreen_v1(Self *self)
{
    V3 v00, v10, v20, v30, v40, v50, v60, v70;
    V3 v80, v90, vA0, vB0, vC0, vD0, vE0, vF0;
    s32 i;
    s32 j;
    f32 d0, d1;
    V3 *a;

    if (D_003F786C)
        return;
    if (self->dirty) {
        FUN_00259790(handle_target(&self->ref), 0, &self->p[0], &self->t[0]);
        FUN_00259790(handle_target(&self->ref), 1, &self->p[1], &self->t[1]);
        FUN_00259790(handle_target(&self->ref), 2, &self->p[2], &self->t[2]);
        FUN_00259790(handle_target(&self->ref), 3, &self->p[3], &self->t[3]);
        v3_sub(&v00, &self->p[1], &self->p[0]);
        self->du = v00;
        v3_sub(&v00, &self->p[3], &self->p[1]);
        self->dv = v00;
        v3_mul(&v00, &self->du, 0.15f);
        v3_mul(&v10, &self->dv, 0.1f);
        v50 = self->t[0];
        v3_mul(&v40, &v50, 10.0f);
        v3_sub(&v30, &v40, &v00);
        v3_sub(&v20, &v30, &v10);
        self->t[0] = v20;
        v60 = self->t[1];
        v3_mul(&v40, &v60, 10.0f);
        v3_add(&v30, &v40, &v00);
        v3_sub(&v20, &v30, &v10);
        self->t[1] = v20;
        v70 = self->t[2];
        v3_mul(&v40, &v70, 10.0f);
        v3_sub(&v30, &v40, &v00);
        v3_add(&v20, &v30, &v10);
        self->t[2] = v20;
        v50 = self->t[3];
        v3_mul(&v40, &v50, 10.0f);
        v3_add(&v30, &v40, &v00);
        v3_add(&v20, &v30, &v10);
        self->t[3] = v20;
        self->dirty = 0;
    }
    a = get_pos(D_006C2D60[0].obj);
    d0 = dist_xy(a, get_pos(handle_target(&self->ref)));
    a = get_pos(D_006C2D60[1].obj);
    d1 = dist_xy(a, get_pos(handle_target(&self->ref)));
    self->step = 0.7f;
    if (d0 <= 216.0f || d1 <= 216.0f)
        self->step = 0.5f;
    if (d0 <= 120.0f || d1 <= 120.0f)
        self->step = 0.3f;
    if (d0 <= 60.0f || d1 <= 60.0f)
        self->step = 0.1f;

    v00 = self->p[0];
    v10 = self->t[0];
    v3_mul(&v20, &self->du, 0.05f);
    v3_sub(&v40, &self->t[1], &self->t[0]);
    v3_mul(&v30, &v40, 0.05f);
    v40 = self->p[2];
    v50 = self->t[2];
    v3_mul(&v80, &self->du, 0.05f);
    v3_sub(&vA0, &self->t[3], &self->t[2]);
    v3_mul(&v90, &vA0, 0.05f);
    for (i = 0; i < 21; i++) {
        particle_add(D_004D5628, &v00, &v10, self->step);
        particle_add(D_004D5628, &v40, &v50, self->step);
        if (rnd_n(100) < 20) {
            particle_add(D_004D5628, &v00, &v10, self->step);
            particle_add(D_004D5628, &v40, &v50, self->step);
        }
        v3_acc(&v00, &v20);
        v3_acc(&v10, &v30);
        v3_acc(&v40, &v80);
        v3_acc(&v50, &v90);
    }

    v00 = self->p[0];
    v10 = self->t[0];
    v3_mul(&vA0, &self->dv, 0.05f);
    v20 = vA0;
    v3_sub(&vB0, &self->t[2], &self->t[0]);
    v3_mul(&vA0, &vB0, 0.05f);
    v30 = vA0;
    vA0 = self->p[1];
    vC0 = self->t[1];
    v3_mul(&vD0, &self->dv, 0.05f);
    v3_sub(&vF0, &self->t[3], &self->t[1]);
    v3_mul(&vE0, &vF0, 0.05f);
    for (j = 0; j < 20; j++) {
        v3_acc(&v00, &v20);
        v3_acc(&v10, &v30);
        v3_acc(&vA0, &vD0);
        v3_acc(&vC0, &vE0);
        particle_add(D_004D5628, &v00, &v10, self->step);
        particle_add(D_004D5628, &vA0, &vC0, self->step);
        if (rnd_n(100) < 20) {
            particle_add(D_004D5628, &v00, &v10, self->step);
            particle_add(D_004D5628, &vA0, &vC0, self->step);
        }
    }
}
