/* FUN_002c5cd0: golpe de area de um personagem: particulas nas duas maos e, entre os quadros 0x48 e 0x4F, uma onda
 * em dois sentidos (leques de particulas) que atinge o alvo proximo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Self { char *vt; char p4[0x4AC]; s32 state; s32 p4B4; s32 frame; };
struct Player { char p0[0x6C]; void *obj; char p70[0x48]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern struct Player D_006C2D60[];
extern char D_006CB6C8[], D_006CB670[], D_004D5838[];
extern s32 D_003FAC0C;
extern u32 D_003F7278;

extern void FUN_00259670(void *, s32, V3 *);
extern void particle_add(void *, V3 *, void *, f32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern void LightEffect_construct(void *, V3 *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, f32, f32, f32);
#else
extern void LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
extern void lib_memset(void *, s32, s32);
extern void FUN_00143180(f32 *, V3 *, V3 *, f32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001427d0(V3 *, f32 *, V3 *);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_002ca018(void *, s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

static inline void mclr(f32 *m) { lib_memset(m, 0, 0x30); }
static inline void cpy(V3 *t, V3 *d) { *t = *d; }
static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline f32 rndf(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.000015258789f;
}

void FUN_002c5cd0(struct Self *self)
{
    struct {
        V3 a; f32 p0; V3 b; f32 p1; V3 mid; f32 p2;
        union { struct { V3 half; f32 pad; V3 diff; f32 pad2; } s; V3 dirs[2]; } u;
        f32 m34[12];
        V3 tmp; f32 p3; V3 q; f32 p4; V3 r; f32 p5;
    } l;
    s32 i, n;

    v3zero(&l.a);
    v3zero(&l.b);
    FUN_00259670(self, 0, &l.a);
    FUN_00259670(self, 1, &l.b);
    particle_add(D_006CB6C8, &l.a, D_004D5838, 0.0f);
    particle_add(D_006CB6C8, &l.b, D_004D5838, 0.0f);
    if (self->frame >= 0x48) if (self->frame < 0x50) {
        v3sub(&l.u.s.diff, &l.b, &l.a);
        v3scale(&l.u.s.half, &l.u.s.diff, 0.5f);
        v3sub(&l.mid, &l.b, &l.u.s.half);
        face_sprite_add(&l.mid, 50.0f, 50000.0f, 100, 100, 200, 200, D_003FAC0C, 0, 6);
        if (self->frame == 0x4B) {
#ifdef __mips__
            LightEffect_construct(FUN_0017b380(200), &l.mid, 100.0f, 200.0f, 100.0f, 128.0f, 100.0f, 100.0f, 200.0f, 0.0f, 0, 0,
                         150.0f, 150.0f, 1.0f, 0.2f);
#else
            LightEffect_construct(FUN_0017b380(200), &l.mid, 0, 0, 100.0f, 200.0f, 100.0f, 128.0f, 100.0f, 100.0f, 200.0f, 0.0f, 150.0f, 150.0f, 1.0f, 0.2f);
#endif
            { V3 *p0 = &l.u.dirs[0]; V3 *p1 = &l.u.dirs[1]; p0->x = 1.0f; p0->y = 0.0f; p0->z = 1.0f; p1->x = -1.0f; p1->y = 0.0f; p1->z = 1.0f; }
            for (i = 0; i < 2; i++) {
                mclr(l.m34);
                cpy(&l.tmp, &l.u.dirs[i]);
                FUN_00143180(l.m34, &l.mid, &l.tmp, 1.0f);
                for (n = 199; n >= 0; n--) {
                    s32 ang = (u16)(FUN_00188c60(self) % 0xFFFE);
                    f32 s = FUN_00142c98(ang);

                    v3set(&l.tmp, s, FUN_00142d50(ang), 0.0f);
                    FUN_001427d0(&l.tmp, l.m34, &l.tmp);
                    v3scale(&l.tmp, &l.tmp, 75.0f);
                    particle_add(D_006CB6C8, &l.mid, &l.tmp, 0.0f);
                }
                for (n = 99; n >= 0; n--) {
                    V3 *p = &l.r;

                    v3set(&l.r, rndf() * 2.0f - 1.0f, rndf() * 2.0f - 1.0f, rndf() * 2.0f - 1.0f);
                    v3scale(p, p, rsqrt_approx(l.r.x * l.r.x + l.r.y * l.r.y + l.r.z * l.r.z));
                    l.q = *p;
                    v3scale(&l.tmp, &l.q, 50.0f);
                    particle_add(D_006CB670, &l.mid, &l.tmp, 0.0f);
                }
                if (FUN_002ca018(self, i) < 144.0f) {
                    V3 *t = POS(D_006C2D60[i].obj);

                    v3sub(&l.q, t, POS(self));
                    v3scale(&l.q, &l.q, rsqrt_approx(l.q.x * l.q.x + l.q.y * l.q.y + l.q.z * l.q.z));
                    l.tmp = l.q;
                    v3scale(&l.tmp, &l.tmp, 200.0f);
                    FUN_00163408(100.0f, 150.0f, D_006C2D60[i].obj, self, 0x10000000, 0, 0, 0, &l.tmp);
                }
            }
        }
    }
    if (self->frame >= 0x8C)
        self->state = 4;
}
