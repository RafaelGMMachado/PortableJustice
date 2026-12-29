#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

typedef struct Probe {
    char *vt;               /* 0x00 */
    char p04[8];
    f32 r;                  /* 0x0C */
    char p10[0x50];
} Probe;                    /* 0x60 */

typedef struct Handle { struct { char p[0xC]; void *p0C; } *p; } Handle;

extern char D_003B7AA8[];
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00182890(BYREF(V3), BYREF(V3), char **, s32);
extern void *handle_target(void *);
extern s32 FUN_00186638(void *, void *, f32 *);
extern s32 FUN_001866a8(void *, void *, f32 *, s32);
extern s32 FUN_00186728(void *, void *, f32 *);
extern s32 FUN_001867b8(void *, void *, f32 *);
extern Probe *GameObject_construct_00188710(Probe *, s32);
extern void GameObject_v2(Probe *, V3 *);
extern void boss_DummyObj_v21(Probe *, s32);
extern f32 FUN_001b5610(void *, V3 *, f32);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define RAD(o) VCALL(PFF, o, 0x28)

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline s32 h_valid(Handle *h)
{
    s32 r = 0;
    if (h->p) r = h->p->p0C != 0;
    return r;
}
static inline Probe *probe_ctor(Probe *p)
{
    GameObject_construct_00188710(p, 0);
    p->vt = D_003B7AA8;
    return p;
}

/* Altura do chao sob o objeto: o maior valor entre o terreno e os objetos em volta. */
f32 FUN_001b59c8(void *self, char *obj)
{
    V3 lo, hi;
    char *list[64];
    f32 best = -100000.0f;
    s32 i = 0;
    s64 flags;
    f32 h, r;

    flags = actor_get_flags(obj);
    FUN_00188fd0(obj, actor_get_flags(obj) & ~(s64)0x200);
    v3_set(&lo, POS(obj)->x - RAD(obj), POS(obj)->y - RAD(obj), POS(obj)->z - 1000.0f);
    v3_set(&hi, POS(obj)->x + RAD(obj), POS(obj)->y + RAD(obj), POS(obj)->z + 1000.0f);
    FUN_00182890(BYREF_ARG(lo), BYREF_ARG(hi), list, 64);
    for (i = 0; list[i]; i++) {
        char *o = list[i];

        if (actor_get_flags(o) & 0x200) continue;
        if (o == obj) continue;
        if (h_valid(VCALL(PFP, VCALL(PFP, o, 0x130), 0x30))) {
            if (actor_get_flags(obj) & actor_get_flags(handle_target(VCALL(PFP, VCALL(PFP, o, 0x130), 0x30))) & ((s64)0xC000 << 21))
                continue;
        }
        if ((actor_get_flags(obj) & 0x2000) && (actor_get_flags(o) & 0x2000)) {
            FUN_001867b8(obj, o, &best);
        } else if (actor_get_flags(obj) & 0x2000) {
            FUN_00186728(obj, o, &best);
        } else if (actor_get_flags(o) & 0x2000) {
            Probe p;
            V3 d, t;
            Probe *pp;

            probe_ctor(&p);
            p.r = VCALL(PFF, obj, 0x38) + 1000.0f;
            pp = &p;
            v3_set(&d, 0.0f, 0.0f, -500.0f);
            v3_add(&t, POS(obj), &d);
            GameObject_v2(pp, &t);
            FUN_00188fd0(pp, actor_get_flags(obj));
            FUN_001866a8(pp, o, &best, 1);
            boss_DummyObj_v21(pp, 2);
        } else {
            FUN_00186638(obj, o, &best);
        }
    }
    if (actor_get_flags(obj) != flags)
        FUN_00188fd0(obj, flags);
    r = fmax_s(6.0f, RAD(obj) * 0.5f);
    lo = *POS(obj);
    h = FUN_001b5610(self, &lo, r);
    if (best == -100000.0f) return h;
    return best < h ? h : best;
}
