#include "../include/function_names.h"
#include "../include/target_mask.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj {
    VEnt *vt;
    char p4[0x58];
    s32 h5C;            /* 0x5C */
} Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Node {
    struct Node *next;
    char p4[8];
    Obj *obj;           /* 0x0C */
} Node;
typedef struct List { Node *head; } List;
typedef struct Arma {
    char p0[8];
    f32 dano;           /* 0x08 */
} Arma;
typedef struct Self {
    Obj *centro;        /* 0x00 */
    Arma *arma;         /* 0x04 */
    s32 flags;          /* 0x08 */
    char pC[0x18];
    s32 area;           /* 0x24 */
} Self;

extern V3 D_004D5838;
extern const char D_003E46D8[];
extern Obj *handle_target(void *);
extern void handle_set(Handle *, Obj *);
extern void list_free_all(void *);
extern s32 lib_fixunssfsi(f32);
extern s32 FUN_00163408(f32, f32, Obj *, Obj *, u32, s32, s32, s32, V3 *);
extern void FUN_001acd30(Obj *, Obj *, const char *);
extern void FUN_00322348(V3 *, f32, s16, f32, f32, TargetMask, List *, s32, s32, s32, s32);
extern u64 actor_get_flags(Obj *);
extern void FUN_001ad6f8(V3 *, s32, s32, s32, s32, u32, f32);

#define VC(R, o, n) ({ Obj *_o = (Obj *)(o); ((R (*)(void *))_o->vt[n].fn)((char *)_o + _o->vt[n].delta); })

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void impulso(V3 *d)
{
    V3 n = *d;

    v3_scale(d, 300.0f);
}

static inline void busca(Obj *o, List *l)
{
    V3 p = *VC(V3 *, o, 1);

    FUN_00322348(&p, 36.0f, 0, -1.0f, 0.0f, 0, l, 0, 0, 0, 0);
}

static inline void v3_norm(V3 *v)
{
    v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
}

void RainingArrowEffect_v6(Self *self, Obj *src, Obj *tgt, s32 a3, s32 a4)
{
    Obj *dono;
    union { Handle h; List l; char t[16]; } u;

    u.h.p = 0;
    handle_set(&u.h, handle_target(&src->h5C));
    dono = handle_target(&u.h);
    list_free_all(&u.h);
    if (!self->area) {
        FUN_00163408(self->arma->dano, self->arma->dano, tgt, src,
                     (self->flags & 0x100) ? 0x08000800 : 0x08000000, 0, a3, a4, &D_004D5838);
        FUN_001acd30(tgt, dono, D_003E46D8);
    } else {
        V3 dir __attribute__((aligned(16)));
        V3 *pd;

        {
            V3 *a = VC(V3 *, tgt, 1);
            V3 *b = VC(V3 *, self->centro, 1);

            v3_sub(&dir, a, b);
        }
        v3_norm(&dir);
        pd = &dir;
        impulso(&dir);
        FUN_00163408(self->arma->dano, self->arma->dano, tgt, src,
                     (self->flags & 0x100) ? 0x08000800 : 0x08000000, 0, a3, a4, pd);
        FUN_001acd30(tgt, dono, D_003E46D8);
        {
            Node *no;

            u.l.head = 0;
            busca(src, &u.l);
            for (no = u.l.head; no != 0; no = no->next) {
                Obj *o = no->obj;

                if (o != tgt && o != src && !(actor_get_flags(o) & 0x800000000ULL)) {
                    V3 *a = VC(V3 *, o, 1);
                    V3 *b = VC(V3 *, self->centro, 1);

                    {
                        V3 n __attribute__((aligned(16)));

                        v3_sub(&n, a, b);
                        dir = n;
                        v3_norm(&dir);
                        n = dir;
                        v3_scale(&dir, 300.0f);
                    }
                    FUN_00163408(self->arma->dano, self->arma->dano, o, src, 0x08000000, 0, a3, a4, pd);
                    FUN_001acd30(o, dono, D_003E46D8);
                    {
                        V3 *p = VC(V3 *, tgt, 1);
                        s32 x = VC(s32, tgt, 11);
                        s32 y = VC(s32, tgt, 13);

                        FUN_001ad6f8(p, 6, 1, x, y, 0, 10.0f);
                    }
                }
            }
            list_free_all(&u.l);
        }
    }
}
