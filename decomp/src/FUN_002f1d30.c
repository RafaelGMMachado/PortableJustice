/* FUN_002f1d30: sopro giratorio do chefe: solta um anel de particulas que gira a frente dele e um jato na direcao
 * do olhar; a cada 15 quadros empurra e fere os jogadores perto e a frente, e recupera vida. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Self {
    VE *vt;
    s16 ang;                /* 0x04 */
    char p6[0x512];
    Obj *held;              /* 0x518 */
} Self;
struct Tab { char p0[0x6C]; Obj *obj; char p70[0x48]; };   /* 0xB8 por jogador */

#ifdef __mips__
asm(".extern D_003F9C2C, 4");
#endif
extern s32 D_003F9C2C;
extern s32 D_003F7EA8;
extern struct { u32 v; } D_003F7278;  /* em struct: a gravacao vale como possivel apelido de self->ang */
extern s32 D_003F736C;
extern struct Tab D_006C2D60[];
extern char D_006CC7B0[], D_006CC808[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void FUN_00143180(Mat34 *, BYREF(V3), BYREF(V3), f32);
extern void FUN_001427d0(V3 *, Mat34 *, V3 *);
extern void particle_add(char *, V3 *, V3 *, f32);
extern f32 FUN_002ca018(void *, s32);
extern s32 FUN_002ca3d0(void *, s32);
extern s64 actor_get_flags(void *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00128150(void *, s32, V3 *, s32, s32, s32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, void *, void *, void *);
#ifdef __mips__
extern void FUN_00188d68(V3 *, void *);
#define DIR(r, o) FUN_00188d68(&(r), o)
#else
extern V3 FUN_00188d68(void *);
#define DIR(r, o) ((r) = FUN_00188d68(o))
#endif

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline V3 v3_norm(V3 *v)
{
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    f32 sc = *(f32 *)&k;

    v->x = v->x * sc;
    v->y = v->y * sc;
    v->z = v->z * sc;
    return *v;
}
static inline void face(V3 *r, Self *o)
{
    f32 c = FUN_00142c98(o->ang);
    f32 s = FUN_00142d50(o->ang);

    v3_set(r, c, s, 0.0f);
}
static inline void mat_zero(Mat34 *m) { lib_memset(m, 0, sizeof(*m)); }
static inline f32 rndf(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return (s32)(D_003F7278.v >> 16) * (1.0f / 65536.0f);
}
static inline V3 *getpos(void *o)
{
    VE *e = &((Obj *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline f32 alto(void *o)
{
    VE *e = &((Obj *)o)->vt[7];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}
/* medidor de vida: 9 = maximo, 10 = poe, 11 = atual */
static inline Obj *vida(void *o)
{
    VE *e = &((Obj *)o)->vt[41];

    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}
static inline f32 vmax(Obj *o)
{
    VE *e = &o->vt[9];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}
static inline f32 vcur(Obj *o)
{
    VE *e = &o->vt[11];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

void FUN_002f1d30(Self *self)
{
    V3 p, t, dir;
    Mat34 gira, base;
    V3 v, w, d2, d3;
    f32 zero;
    Mat34 *m;
    s32 i;

    p = *getpos(self);
    p.z += alto(self) * 0.8f;
    face(&dir, self);
    zero = dir.z;
    v3_set(&t, dir.x * 15.0f, dir.y * 15.0f, zero);
    v3_add(&p, &p, &t);
    mat_zero(&gira);
    FUN_00140fb0(&gira);
    D_003F9C2C += 1000;
    if (D_003F9C2C > 0xFFFE)
        D_003F9C2C = 0;
    FUN_00141bf0(&gira, 1, D_003F9C2C);
    mat_zero(&base);
    m = &base;
    v3_set(&t, FUN_00142d50(self->ang), -FUN_00142c98(self->ang), zero);
    FUN_00143180(m, BYREF_ARG(p), BYREF_ARG(t), 1.0f);
    D_003F7EA8 = 0;
    for (i = 0; i <= 0xFFFD; i += 2000) {
        v3_set(&v, FUN_00142c98(i), FUN_00142d50(i), FUN_00142d50(i));
        v3_mul(&t, &v, 15.0f);
        FUN_001427d0(&t, m, &t);
        FUN_001427d0(&t, &gira, &t);
        v3_add(&v, &p, &t);
        face(&d2, self);
        v3_set(&w, d2.x * 60.0f, d2.y * 60.0f, d2.z);
        particle_add(D_006CC7B0, &v, &w, d2.z);
    }
    for (i = 0; i < 10; i++) {
        f32 zero;

        DIR(w, self);
        v3_mul(&v, &w, 25.0f);
        v3_add(&t, &p, &v);
        face(&d3, self);
        zero = d3.z;
        v3_mul(&w, &d3, rndf() * 90.0f + 20.0f);
        v3_add(&v, &t, &w);
        t = v;
        v3_set(&w, FUN_00142c98(self->ang), FUN_00142d50(self->ang), zero);
        v3_mul(&v, &w, -60.0f);
        particle_add(D_006CC808, &t, &v, zero);
    }
    if (D_003F736C % 15 == 0) {
        s32 k;

        for (k = 0; k < 2; k++) {
            if (FUN_002ca018(self, k) < 90.0f && FUN_002ca3d0(self, k) < 40.0f
                && !(actor_get_flags(D_006C2D60[k].obj) & 0x800000)) {
                V3 *a = getpos(self);
                V3 *b = getpos(D_006C2D60[k].obj);

                v3_set(&t, a->x - b->x, a->y - b->y, 0.0f);
                v = v3_norm(&t);
                v3_scale(&t, 120.0f);
                if (D_006C2D60[k].obj != self->held)
                    FUN_00128150(D_006C2D60[k].obj, 15, &t, 0, 0, 0);
                FUN_00163408(40.0f, 40.0f, D_006C2D60[k].obj, self, 0x200, 0, 0, 0, 0);
                if (vcur(vida(self)) + 30.0f < vmax(vida(self)))
                {
                    Obj *m = vida(self);
                    VE *e = &m->vt[10];

                    ((void (*)(void *, f32))e->f)((char *)m + e->d, vcur(vida(self)) + 30.0f);
                }
            }
        }
    }
    D_003F7EA8 = 1;
}
