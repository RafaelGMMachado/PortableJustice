/* FUN_00123858: atualiza um efeito ligado a um personagem: raio em espiral (estado 1) ou area
 * circular com faiscas (estado 2). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Self {
    s32 f0;
    s32 owner;                  /* 0x04 */
    VEnt *vt;                   /* 0x08 */
    s32 state;                  /* 0x0C */
    V3 from;                    /* 0x10 */
    V3 to;                      /* 0x1C */
    s32 pad28;
    s32 ring;                   /* 0x2C */
    s32 burst;                  /* 0x30 */
} Self;

extern char D_004D4708[];
extern char D_004D4760[];
extern V3 D_004D5838;
extern s32 D_003F736C;
extern s32 D_003F7EA8;
asm(".extern D_003F7EA8, 16");
extern struct { u32 v; } D_003F7278;

extern Obj *handle_target(void *);
extern s64 actor_get_flags(void *);
extern s32 FUN_001c5090(V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_0018e238(s32);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018e058(s32, V3 *, V3 *, f32);
extern f32 lib_cosf(f32);
extern f32 lib_sinf(f32);

static inline void *vptr(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vflt(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

s32 EffectMarsLamp_v2(Self *self)
{
    V3 mid, a, p, q, ofs, dir;

    if (vint(vptr(handle_target(&self->owner), 38), 10)
        || vflt(vptr(handle_target(&self->owner), 41), 11) < 0.0f
        || (actor_get_flags(handle_target(&self->owner)) & 0x800000)) {
        if (self) {
            VEnt *e = &self->vt[21];

            ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
        }
        return 0;
    }
    v3_add(&a, &self->to, &self->from);
    v3_mul(&mid, &a, 0.5f);
    if (FUN_001c5090(&mid, -60.0f))
        return 1;
    D_003F7EA8 = 0;
asm("" : "=m"(self->state) : "m"(D_003F7EA8));    if (self->state == 1) {
        f32 t;
        s32 ang = 0;

        v3_sub(&a, &self->to, &self->from);
t = 0.0f; do {
f32 z, c, s;
            v3_mul(&q, &a, t);
            v3_add(&p, &self->from, &q);
            q = p;
            c = FUN_00142c98(D_003F736C * 500 + ang);
            s = FUN_00142d50(D_003F736C * 500 + ang);
            ang += 0x51E;
v3_set(&ofs, c * 3.0f, s * 3.0f, 0.0f); z = ofs.z; v3_add(&p, &p, &ofs); v3_sub(&q, &q, &ofs); particle_add(D_004D4708, &p, &D_004D5838, z); particle_add(D_004D4708, &q, &D_004D5838, z);
t += 0.02f; asm("" : "=f"(t) : "0"(t), "f"(z), "f"(z)); } while (t < 0.85f);
    } else if (self->state == 2) {
        if (!FUN_0018e238(self->ring)) {
            self->burst = 0;
            self->ring = FUN_0018de00(6, 10, 1.0f, 0x12, 0x80, 0x80, 0xC8, 0x20);
        }
        if (!self->burst) {
            f32 ang, z;
            f32 step = 32767.0f / 32.0f;

            self->burst = 1;
            for (ang = -step; ang <= 32767.0f; ang += step) {
                v3_set(&a, lib_cosf(ang) * 22.0f, lib_sinf(ang) * 22.0f, 0.0f);
                v3_add(&p, &self->to, &a);
                v3_add(&q, &self->from, &a);
                z = a.z;
                FUN_0018e058(self->ring, &p, &q, 1.0f);
                if (ang < z)
                    FUN_0018e058(self->ring, &p, &q, 1.0f);
            }
        }
        if (self->burst) {
            if ((s32)(rnd() % 100) < 20) {
                u16 n = rnd() % 0xFFFE;

                v3_set(&dir, FUN_00142c98(n), FUN_00142d50(n), 0.0f);
                v3_mul(&q, &dir, (f32)(s32)rnd() * 0.0000152587890625f);
                v3_mul(&p, &q, 20.0f);
                v3_add(&a, &self->from, &p);
                particle_add(D_004D4760, &a, &D_004D5838, dir.z);
            }
        }
    }
    D_003F7EA8 = 1;
    return 1;
}
