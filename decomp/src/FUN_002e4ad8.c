/* FUN_002e4ad8: faíscas elétricas de um personagem: às vezes liga dois ossos sorteados com um raio e sempre solta uma
 * fagulha em cada um dos dois ossos fixos. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Handle { void *ref; } Handle;
typedef struct Bones { s32 id[2]; } Bones;
struct Self { char *vt; s16 yaw; };
struct Fx { s32 beam; V3 a; V3 b; s32 life; Handle h; };
struct Mgr { char p0[0x5C]; s32 count; char p60[0x194]; struct Fx *slot[60]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define YAW(o) vint(o, 0x18)
#define SKEL(o) vget(vget(o, 0x138), 0x10)

extern u32 D_003F7278;
extern Bones D_003F9B68[];
extern char D_006CC270[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017c778(s32);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, f32 *, void *, f32);
extern s32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void particle_add(void *, V3 *, V3 *, f32);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void FUN_00259670(void *, s32, V3 *);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern struct Mgr *FUN_00296300(void);
extern void FUN_00297f10(V3 *, f32);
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
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void v3zero(V3 *v) { v3set(v, 0.0f, 0.0f, 0.0f); }
static inline void v3inc(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline s32 chance(s32 n) { return (s32)(rnd() % 100) < n; }
static inline f32 rndf(void) { return (f32)(s32)rnd() * 0.000015258789f; }
static inline struct Fx *fxnew(void)
{
    struct Fx *e = FUN_0017c778(sizeof(struct Fx));

    v3zero(&e->a);
    v3zero(&e->b);
    e->h.ref = 0;
    handle_set(&e->h, 0);
    return e;
}
static inline struct Fx **row(struct Fx **t, s32 i) { return (struct Fx **)((char *)t + i * 4); }
static inline void cpy(V3 *a, V3 *b) { *a = *b; }
#ifdef __mips__
static inline s32 beam(V3 *a, V3 *b) { return FUN_0018eb40(a, b, 40.0f, 200, 8, 0xC87864FF, 0.5f); }
#else
static inline s32 beam(V3 *a, V3 *b) { return FUN_0018eb40(a, b, 200, 8, 0xC87864FF, 40.0f, 0.5f); }
#endif
#define BONEPOS(n, q) { \
        void *sk = SKEL(self); \
        void *mt = vget(vget(vget(self, 0x120), 0x40), 0x58); \
        s32 yaw; \
        V3 *out; \
        l.d = *POS(self); \
        pd = &l.d; \
        yaw = YAW(self); \
        out = q; \
        FUN_00180f88(sk, mt, pd, yaw, n, out, 0, 0, vflt(self, 0x78)); }

void FUN_002e4ad8(struct Self *self)
{
    struct {
        V3 a; f32 p0; union { V3 b; Bones bn; f32 pad[4]; } u; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5; V3 g; f32 p6;
    } l;
    s32 i;

    l.a = *POS(self);
    if (l.a.x > -125.0f && l.a.x < 125.0f && l.a.y > 450.0f)
        FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    if (chance(15)) {
        s32 n = FUN_00180d48(SKEL(self));

        if (n > 0) {
            s32 life = 7;
            s32 b0 = FUN_00188c60(self) % n;
            s32 b1 = FUN_00188c60(self) % n;
            struct Mgr *mgr;
            V3 *ub;
            s32 k;
            V3 *pd;

            v3zero(&l.u.b);
            v3zero(&l.c);

            BONEPOS(b0, (ub = &l.u.b))

            BONEPOS(b1, &l.c)

            mgr = FUN_00296300();

            for (k = 0; k < 60; k++) {  struct Fx **slot = row(mgr->slot, k); if (!*slot) { struct Fx *e = fxnew();

                    e->a = l.u.b;
                    e->b = l.c;
                    asm("" : "=r"(life) : "0"(life), "m"(e->b.x)); /* o store de life espera a cópia de b e cai no slot do jal */
                    e->life = life;
                    handle_set(&e->h, 0);
                    {
                        void *r = e->h.ref;
                        cpy(&l.e, &l.u.b);
                        cpy(&l.f, &l.c);
                        if (r) {
                            v3inc(&l.e, POS(handle_target(&e->h)));
                            v3inc(&l.f, POS(handle_target(&e->h)));
                        }
                    }
#ifdef __mips__
                    e->beam = FUN_0018eb40(&l.e, &l.f, 40.0f, 200, 8, 0xC87864FF, 0.5f);
#else
                    e->beam = FUN_0018eb40(&l.e, &l.f, 200, 8, 0xC87864FF, 40.0f, 0.5f);
#endif
                    *slot = e;
                    mgr->count++;
 break; } }
            asm("" : : "r"(ub)); /* peso de alocação de ub */
            if (chance(25))

                FUN_00297f10(ub, 15.0f);
        }
    }
    l.u.bn = D_003F9B68[0];
    for (i = 0; i < 2; i++) {
        v3zero(&l.c);
        FUN_00259670(self, l.u.bn.id[i], &l.c);
        {
            V3 *p = &l.g;

            l.g.x = 2.0f * rndf() - 1.0f;
            l.g.y = 2.0f * rndf() - 1.0f;
            l.g.z = 2.0f * rndf() - 1.0f;
            v3scale(p, p, rsqrt_approx(l.g.x * l.g.x + l.g.y * l.g.y + l.g.z * l.g.z));
            l.e = *p;
        }
        v3scale(&l.d, &l.e, 0.5f);
        {
            f32 s = FUN_00142c98(self->yaw);

            v3set(&l.f, s, FUN_00142d50(self->yaw), 0.0f);
        }
        v3scale(&l.e, &l.f, 1.5f);
        v3add(&l.c, &l.c, &l.e);
        particle_add(D_006CC270, &l.c, &l.d, FUN_00188c88(self) * 0.19f);
    }
}
