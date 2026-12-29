#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Self {
    char p0[8];
    VEnt *vt;        /* 0x08 */
    s32 fC;
    s32 f10;
    void *f14;
    s32 handle;      /* 0x18 */
} Self;

extern u32 D_003F7278;
extern char D_003F7208[];
extern char D_003CAEA8[];

extern void *lump_get_entry(char *, char *, s32);
extern void *handle_target(s32 *);
extern void FUN_001a4640(void *, V3 *, f32);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, f32 *, s32, f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 vcolor(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((u32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void rnd_ball(V3 *out, V3 *r)
{
    r->x = 0.0f;
    r->y = 0.0f;
    r->z = 0.0f;
    do {
        r->x = 2.0f * frand() - 1.0f;
        r->y = 2.0f * frand() - 1.0f;
        r->z = 2.0f * frand() - 1.0f;
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    *out = *r;
}

/* troca o byte alto da cor; os dois ramos iguais reproduzem o jogo (a mascara
 * chega ao `and` como valor, nao como constante). */
static inline u32 with_alpha(u32 color, s32 alpha)
{
    u32 c;

    if (color)
        c = 0xFFFFFF;
    else
        c = 0xFFFFFF;
    c &= color;
    c |= alpha << 24;
    return c;
}

/* Fagulhas nos pontos da animacao enquanto o efeito dura (nomes sao hipoteses). */
s32 EffectRespawn_v2(Self *self)
{
    s32 *h;
    Obj *o;
    f32 t;
    s32 n, i;
    V3 v, pos, b, r1, b2, r2;
    f32 height;

    if (self->fC == 0) {
        void *snd = lump_get_entry(D_003F7208, D_003CAEA8, 1);

        v = *(V3 *)vobj(handle_target(&self->handle), 1);
        FUN_001a4640(snd, &v, 1.0f);
    }
    if (++self->fC > self->f10) {
        if (self) {
            VEnt *e = &self->vt[21];

            ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
        }
        return 0;
    }
    t = (f32)self->fC / (f32)self->f10;
    h = &self->handle;
    n = FUN_00180d48(vobj(vobj(handle_target(h), 39), 2));
    if (n) {
        u32 color = vcolor(vobj(handle_target(h), 39), 10);

        o = vobj(handle_target(h), 39);
        {
            VEnt *e = &o->vt[11];

            ((void (*)(void *, u32))e->fn)((char *)o + e->delta, with_alpha(color, 0xFF - (s32)(t * 255.0f)));
        }
        for (i = 0; i < n; i++) {
            void *a, *bn, *d;

            v3_set(&v, 0.0f, 0.0f, 0.0f);
            a = vobj(vobj(handle_target(h), 39), 2);
            bn = vobj(vobj(vobj(handle_target(h), 36), 8), 11);
            pos = *(V3 *)vobj(handle_target(h), 1);
            d = vobj(handle_target(h), 3);
            FUN_00180f88(a, bn, &pos, d, i, &v, &height, 0, 1.0f);
            rnd_ball(&b, &r1);
            v3_mul(&pos, &b, 1.4f);
            rnd_ball(&b2, &r2);
            v3_mul(&b, &b2, 4.0f);
            v3_add(&v, &v, &b);
            particle_add(self->f14, &v, &pos, 0.0f);
        }
    }
    return 1;
}
