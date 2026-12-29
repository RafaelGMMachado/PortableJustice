/* FUN_002a6110: efeito de energia de um personagem ligado a dois alvos: toca o som uma vez, solta fagulhas em quatro
 * pontos e desenha duas espirais opostas até cada alvo ativo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Handle { void *ref; } Handle;
struct Self { char *vt; char p4[0x94]; V3 p[4]; s32 sound; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern char D_003E5750[], D_003E5760[];
extern u32 D_003F7278;
extern s32 D_003F736C;
asm(".extern D_003F9940, 2");
extern s8 D_003F9940[2];
extern Handle D_003FBB40[2];
extern char D_006CA8B0[], D_006CA908[], D_006CA960[];

extern s32 FUN_00119690(void);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lump_get_entry(char *, char *, s32);
extern f32 FUN_00188c88(void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001a36b8(s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void *handle_target(Handle *);
extern s32 lib_fixunssfsi(f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void v3inc(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }
static inline f32 rndf(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}
void AltDimensionPortal_v23(struct Self *self)
{
    struct {
        V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5; V3 g; f32 p6; V3 h; f32 p7;
    } l;
    s32 i, j, m, n;

    if (self->sound && !FUN_00119690()) {
        void *snd = lump_get_entry(D_003E5750, D_003E5760, 1);

        if (snd) {
            s32 v0, v1, v2;

            l.a = *POS(self);
            v0 = FUN_001a4640(snd, &l.a, 1.0f);
            l.a = *POS(handle_target(&D_003FBB40[0]));
            v1 = FUN_001a4640(snd, &l.a, 1.0f);
            l.a = *POS(handle_target(&D_003FBB40[1]));
            v2 = FUN_001a4640(snd, &l.a, 1.0f);
            FUN_001a36b8(v0);
            FUN_001a36b8(v1);
            FUN_001a36b8(v2);
            self->sound = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 3; j >= 0; j--) {
            V3 *p = POS(self);

            v3sub(&l.a, &self->p[i], p);
            v3scale(&l.b, &l.a, rndf() * 0.6f + 0.4f);
            v3add(&l.c, POS(self), &l.b);
            v3sub(&l.e, &l.c, &self->p[i]);
            v3scale(&l.e, &l.e, rsqrt_approx(l.e.x * l.e.x + l.e.y * l.e.y + l.e.z * l.e.z));
            l.d = l.e;
            v3scale(&l.d, &l.d, 20.0f);
            particle_add(D_006CA8B0, &l.c, &l.d, 0.0f);
        }
    }
    for (m = 0; m < 2; m++) {
        if (D_003F9940[m] > 0) {
            V3 *p = POS(handle_target(&D_003FBB40[m]));

            v3sub(&l.b, p, POS(self));
            v3scale(&l.a, &l.b, 0.5f);
            p = POS(self);
            v3sub(&l.c, p, POS(handle_target(&D_003FBB40[m])));
            v3scale(&l.b, &l.c, 0.5f);
            for (n = 19; n >= 0; n--) {
                f32 r = FUN_00188c88(self);
                f32 w = r * 65534.0f;

                v3scale(&l.c, &l.a, r);
                v3scale(&l.f, &l.b, r);
                {
                    s32 ang = (s32)(w + (f32)(D_003F736C * 600));
                    f32 s = FUN_00142c98(ang);
                    f32 c = FUN_00142d50(ang);
                    f32 z = FUN_00142d50(ang);

                    r *= 7.0f;
                    v3set(&l.g, s * r, c * r, z * r);
                }
                {
                    s32 ang = (s32)(1.0f - w + (f32)(D_003F736C * 600));
                    f32 s = FUN_00142c98(ang);
                    f32 c = FUN_00142d50(ang);
                    f32 z = FUN_00142d50(ang);

                    v3set(&l.h, s * r, c * r, z * r);
                }
                                v3add(&l.c, &l.c, &l.g);
                v3add(&l.f, &l.f, &l.h);
                v3inc(&l.c, POS(self));
                v3inc(&l.f, POS(handle_target(&D_003FBB40[m])));
                v3scale(&l.g, &l.g, 2.5f);
                v3scale(&l.h, &l.h, 2.5f);
                particle_add(D_006CA908, &l.c, &l.g, 0.0f);
                particle_add(D_006CA908, &l.f, &l.h, 0.0f);
                particle_add(D_006CA960, &l.c, &l.g, 0.0f);
                particle_add(D_006CA960, &l.f, &l.h, 0.0f);
            }
        }
    }
}
