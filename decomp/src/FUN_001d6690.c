/* FUN_001d6690: aterrissagem pesada de um heroi: toca a animacao, solta o efeito no chao e empurra os
 * objetos de uma caixa ao redor. Com f28 != 0, delega ao segundo impulso. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Clip { s32 f0; void *res; } Clip;

typedef struct Obj {
    char *vt;
    char p4[0xA4];
    char pool[0x128];       /* 0x0A8 */
    s64 flags;              /* 0x1D0 */
    char p1D8[0x88];
    Clip *clips;            /* 0x260 */
    char p264[0x104];
    s32 idx;                /* 0x368 */
} Obj;

typedef struct Jump {
    Obj *obj;
    s32 start;              /* 0x04 */
    s32 end;                /* 0x08 */
    s32 fC;
    s32 phase;              /* 0x10 */
    s32 frames;             /* 0x14 */
    s32 attack;             /* 0x18 */
    s32 since;              /* 0x1C */
    s32 until;              /* 0x20 */
    s32 move;               /* 0x24 */
    s32 f28;
    s32 busy;               /* 0x2C */
} Jump;

typedef struct Hero { s32 id; char p4[0xB4]; } Hero;

#define VENT(o, off) ((VEnt *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VEnt *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_00182890(V3 *, V3 *, void **, s32);
extern s32 FUN_001864b8(Obj *, void *, void *, s32);
extern void FUN_001bb550(s32, V3 *, f32, f32);
extern s32 FUN_001ca4f0(void *);
extern void FUN_001d75f0(Jump *);
extern void FUN_00270248(void *, Obj *, f32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void lib_memset(void *, s32, s32);
extern void BreakableCar_type(void);
extern void GameObject_type(void);

extern s32 D_003F7368;
extern struct { s32 v; } D_003F736C;
extern s64 D_003F7D88;
extern Hero D_006C2D60[];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3mul(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }

static inline void v3subk(V3 *p, V3 *k, f32 r) { V3 t; v3mul(&t, k, r); v3sub(p, p, &t); }
static inline void v3addk(V3 *p, V3 *k, f32 r) { V3 t; v3mul(&t, k, r); v3add(p, p, &t); }
static inline void shrink(V3 *p, f32 r) { V3 k; v3set(&k, 0.1f, 0.1f, 10.0f); v3subk(p, &k, r); }
static inline void grow(V3 *p, f32 r) { V3 k; v3set(&k, 0.1f, 0.1f, 10.0f); v3addk(p, &k, r); }
static inline void *cast(void *p) {
    VEnt *v;
    if (p == 0) return 0;
    v = *(VEnt **)p;
    return lib_dynamic_cast(v[0].f, BreakableCar_type, 1, (char *)p + v[0].d, GameObject_type, p);
}

void PlayerStateJumping_v1(Jump *s)
{
    void *res;
    V3 v, off;

    s->frames = -1;
    s->start = D_003F736C.v;
    s->end = D_003F736C.v;
    s->busy = 0;
    s->attack = 0;
    if (s->f28 == 0) {
        s->phase = 0;
        if (FUN_001ca4f0(s->obj) == 1)
            res = s->obj->clips[28].res;
        else if (FUN_001ca4f0(s->obj) == 4)
            res = s->obj->clips[50].res;
        else
            res = s->obj->clips[21].res;
        FUN_00106a88(0.150999f, s->obj->pool, res, 6);

        if (s->obj->flags & ((s64)0x8000 << 20)) {
            V3 *p = POS(s->obj);

            v3set(&off, 0.0f, 0.0f, 12.0f);
            v3sub(&v, p, &off);
            FUN_001bb550(D_003F7368, &v, 3000.0f, 24.0f);
        }

        if (VCALL(PFF, VCALL(PFP, s->obj, 0x138), 0x80) < POS(s->obj)->z) {
            f32 r = VCALL(PFF, s->obj, 0x28);
            V3 max;
            s64 old;
            s32 i;

            v3set(&v, 0.0f, 0.0f, 0.0f);
            v3set(&max, 0.0f, 0.0f, 0.0f);
            max = *POS(s->obj);
            v = max;
            { V3 t;
            { V3 k1; v3set(&k1, 0.1f, 0.1f, 10.0f); v3mul(&t, &k1, r); v3sub(&v, &v, &t); }
            { V3 k2; v3set(&k2, 0.1f, 0.1f, 10.0f); v3mul(&t, &k2, r); v3add(&max, &max, &t); } }
            {
            void *list[5];
            char out[0x10];
            lib_memset(list, 0, sizeof(list));
            old = D_003F7D88;
            D_003F7D88 = 0x800200;
            FUN_00182890(&v, &max, list, 5);
            D_003F7D88 = old;

            for (i = 0; list[i] != 0; i++) {
                void *o = cast(list[i]);

                if (o != 0 && (FUN_001864b8(s->obj, o, out, 0) & 2)) {
                    f32 d;
                    switch (D_006C2D60[s->obj->idx].id) {
                    case 6:
                        d = -25.0f;
                        break;
                    case 2:
                    case 3:
                    case 4:
                        d = -45.0f;
                        break;
                    default:
                        d = -65.0f;
                        break;
                    }
                    FUN_00270248(o, s->obj, d);
                }
            }
        }
    }
    } else {
        FUN_001d75f0(s);
    }
}
