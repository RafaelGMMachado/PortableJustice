#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

struct VE { s16 d; s16 i; void *f; };
struct H { char p[12]; char *w; };
typedef struct H H;
typedef struct Handle { H *p; s32 pad[3]; } Handle;

struct Obj {
    char *vt;       /* 0x000 */
    s16 ang;        /* 0x004 */
    char p6[0x362];
    s32 f368;       /* 0x368 */
};

struct Hit {
    H *a;           /* 0x00 */
    H *b;           /* 0x04 */
    f32 amt;        /* 0x08 */
    f32 amt2;       /* 0x0C */
    u32 flags;      /* 0x10 */
    V3 pos;         /* 0x14 */
    s32 x20;        /* 0x20 */
    s32 x24;        /* 0x24 */
};

struct Row { s32 kind; char p[0xB4]; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef void *(*PFP1)(void *, s32);
typedef s32 (*PFI)(void *);
typedef s16 (*PFS)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFVI)(void *, s32);

#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

extern s32 FUN_001ca4f0(void *);
extern void handle_set(H **, char *);
extern void *handle_target(void *);
extern void list_free_all(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_001bc138(s32, V3 *, V3 *, s32, f32);
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
extern f32 FUN_00166388(void);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s64 actor_get_flags(void *);
extern void FUN_00380f70(void *, s32);
extern s32 FUN_00135668(void *);
extern void FUN_001ca648(void *);
extern void FUN_001ca4e8(void *, s32);
extern s32 FUN_00167d10(void);

extern s32 D_003F7368;
extern s8 D_003F758D;
extern struct Row D_006C2D60[];

static inline void hzero(H **h) { *h = 0; }
static inline void hset(H **h, char *x) { handle_set(h, x); }

/* construtor de copia: o zero e gravado antes de ler o handle de origem */
static inline void hcopy(Handle *h, void *src) { h->p = 0; handle_set(&h->p, handle_target(src)); }

static inline void hit_init(struct Hit *h, void *a, void *b)
{
    hzero(&h->a);
    hset(&h->a, (char *)a);
    hzero(&h->b);
    hset(&h->b, (char *)b);
    h->amt = 0.0f;
    h->flags = 0;
    h->pos.x = 0.0f;
    h->pos.y = 0.0f;
    h->pos.z = 0.0f;
    h->x20 = 0;
    h->x24 = 1;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v2set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }

union FloatBits { f32 f; u32 u; };

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    union FloatBits in, out;

    in.f = x;
    out.u = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

/* devolve o vetor por valor: e a copia que aparece depois da normalizacao */
static inline V3 v3norm(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    return *v;
}

static inline void v2norm(V2 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y);

    v->x *= s;
    v->y *= s;
}

#define WEAPON(o) VCALL(PFP, o, 0x128)
#define OWNER(o) FUN_0025a298(VCALL(PFP, WEAPON(o), 0x18))
#define FLAGS(o) VCALL(PFP, o, 0x138)

void FUN_001ca728(struct Obj *o)
{
    Handle h;
    V3 a, b, d, t;
    V2 dir, dir2;
    struct Hit hit;
    void *tgt;
    s32 kind;

    if (FUN_001ca4f0(o) == 1 || (FUN_001ca4f0(o) == 2 && VCALL(PFI, WEAPON(o), 0x38))) {
        VCALL1(PFV, WEAPON(o), 0x28, o);
        hcopy(&h, VCALL(PFP, WEAPON(o), 0x18));
        tgt = handle_target(&h);
        a = *POS(handle_target(&h));
        b = *POS(o);
        b.z = a.z;
        v3set(&d, a.x - b.x, a.y - b.y, a.z - b.z);
        if (d.x * d.x + d.y * d.y == 0.0f) {
            v3set(&t, FUN_00142c98(o->ang), FUN_00142d50(o->ang), 0.0f);
            d = t;
        }
        t = v3norm(&d);
        {
            f32 r = VCALL(PFF, handle_target(&h), 0x28);
            v3set(&a, a.x + d.x * r, a.y + d.y * r, a.z + d.z * r);
        }
        v3set(&t, a.x - b.x, a.y - b.y, a.z - b.z);
        if (FUN_001bc138(D_003F7368, &b, &t, 0xF, 1.0f) != -1.0f) {
            f32 f = VCALL(PFF, VCALL(PFP, handle_target(&h), 0x148), 0x48);
            f = f / FUN_00166388() + 10.0f;
            FUN_00163408(f, f, tgt, tgt, 0, 0, 0, 0, 0);
        }
        if (actor_get_flags(tgt) & ((s64)0x8000 << 19)) {
            s16 ang;

            t = *POS(tgt);
            ang = VCALL(PFS, o, 0x18);
            v2set(&dir, FUN_00142c98(ang), FUN_00142d50(ang));
            v2norm(&dir);
            dir2 = dir;
            t.x += dir.x * 36.0f;
            t.y += dir.y * 36.0f;
            VCALL1(PFV, tgt, 0x10, &t);
        } else {
            hit_init(&hit, tgt, 0);
            hit.amt = VCALL(PFF, VCALL(PFP, handle_target(&h), 0x148), 0x48);
            VCALL1(PFV, handle_target(&h), 0xF0, &hit);
            FUN_00380f70(&hit, 2);
        }
        if (D_003F758D) {
            if (actor_get_flags(OWNER(o)) & ((s64)0x8000 << 19)) {
                t = *POS(o);
                if (FUN_001b6210(D_003F7368, &t, 8, 24.0f) > 0.1f)
                    FUN_00135668(OWNER(o));
            }
        }
        FUN_001ca648(o);
        kind = D_006C2D60[o->f368].kind;
        if (kind == 9) {
            VCALL1(PFVI, FLAGS(o), 0x48, VCALL(PFI, FLAGS(o), 0x40) & ~2);
        } else if (kind == 11 || kind == 12) {
            VCALL1(PFVI, FLAGS(o), 0x48, VCALL(PFI, FLAGS(o), 0x40) & ~1);
        } else if (kind == 3) {
            if (FUN_00167d10() == 11)
                VCALL1(PFVI, FLAGS(o), 0x48, VCALL(PFI, FLAGS(o), 0x40) & ~1);
        }
        FUN_001ca4e8(o, 0);
        list_free_all(&h.p);
    }
}
