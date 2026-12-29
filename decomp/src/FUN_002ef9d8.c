/* FUN_002ef9d8: efeito de um golpe contra até dois alvos: no quadro 0x59 empurra o alvo e, em todos os quadros,
 * solta duas espirais de fagulhas entre o personagem e o alvo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Obj { char *vt; char p4[0x728]; char *m[22]; s32 cur; s32 p788; s32 state; } Obj;
struct Self { char *vt; char p4[0x4E0]; s32 timer[2]; };
struct Player { char p0[0x6C]; Obj *obj; char p70[0x48]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *, V3 *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vgetf(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern struct Player D_006C2D60[];
extern s32 D_003F7EA8;
extern s32 D_003F736C;
extern char D_003E86A8[], D_003E8790[];
extern char D_006CC7B0[], D_006CC808[];

extern s64 actor_get_flags(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern s32 FUN_00128150(void *, s32, V3 *, s32, s32, s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_001a5a88(char *, char *, void *, f32);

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
static inline void v3inc(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}

void FUN_002ef9d8(struct Self *self)
{
    struct {
        V3 a; f32 p0; V3 tmp; f32 p1; V3 b; f32 p2; V3 c; f32 p3; V3 d; f32 p4; V3 e; f32 p5; V3 f; f32 p6; V3 g; f32 p7; V3 h; f32 p8;
    } l;
    s32 i, n;

    D_003F7EA8 = 0;
    for (i = 0; i < 2; i++) {
        if (--self->timer[i] > 0 && !(actor_get_flags(D_006C2D60[i].obj) & 0x800000)) {
            if (self->timer[i] == 0x59) {
                Obj *o;
                V3 *p;
                void *q;
                struct VE *e;
                s32 k;

                v3sub(&l.a, POS(self), POS(D_006C2D60[i].obj));
                p = &l.a;
                v3scale(p, p, rsqrt_approx(l.a.x * l.a.x + l.a.y * l.a.y + l.a.z * l.a.z));
                k = 4;
                l.tmp = *p;
                v3scale(&l.a, &l.a, 400.0f);
                FUN_00128150(D_006C2D60[i].obj, 0x3C, &l.a, 0, 0, 0);
                FUN_00163408(100.0f, 100.0f, D_006C2D60[i].obj, 0, 0, 0, 0, 0, 0);
                o = D_006C2D60[i].obj;
                e = VENT(o->m[o->cur] + 0xC, 0x28);
                if (((PFII)e->f)(o->m[o->cur] + e->d, k))
                    o->state = k;
                q = vget(D_006C2D60[i].obj, 0x118);
                e = VENT(q, 0x30);
                ((PFV)e->f)((char *)q + e->d, D_006C2D60[i].obj, &l.a);
                FUN_001a5a88(D_003E8790, D_003E86A8, D_006C2D60[i].obj, 1.0f);
            }
            l.a = *POS(self);
            l.a.z += vgetf(self, 0x38) * 0.5f;
            l.b = *POS(D_006C2D60[i].obj);
            l.b.z += vgetf(D_006C2D60[i].obj, 0x38) * 0.5f;
            v3set(&l.c, (l.b.x - l.a.x) * 0.5f, (l.b.y - l.a.y) * 0.5f, (l.b.z - l.a.z) * 0.5f);
            v3sub(&l.e, &l.a, &l.b);
            v3scale(&l.d, &l.e, 0.5f);
            for (n = 19; n >= 0; n--) {
                f32 r = FUN_00188c88(self);
                f32 w = r * 65534.0f;

                v3scale(&l.e, &l.c, r);
                v3scale(&l.f, &l.d, r);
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
                v3add(&l.e, &l.e, &l.g);
                v3add(&l.f, &l.f, &l.h);
                v3inc(&l.e, &l.a);
                v3inc(&l.f, &l.b);
                v3scale(&l.g, &l.g, 2.5f);
                v3scale(&l.h, &l.h, 2.5f);
                particle_add(D_006CC808, &l.e, &l.g, 0.0f);
                particle_add(D_006CC808, &l.f, &l.h, 0.0f);
                particle_add(D_006CC7B0, &l.e, &l.g, 0.0f);
                particle_add(D_006CC7B0, &l.f, &l.h, 0.0f);
            }
        }
    }
    D_003F7EA8 = 1;
}
