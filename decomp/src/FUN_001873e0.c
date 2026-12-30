/* FUN_001873e0: raio a partir de pos na direção dir: devolve bit 0 se bateu no cenário e bit 1 se bateu num ator,
 * com a distância, a normal e o ator. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Node { V3 pos; V3 vel; } Node;

/* Corda (sistema de pontos). */
typedef struct Rope {
    s32 n;              /* 0x00 */
    s32 f4;
    f32 len;            /* 0x08 */
    char pC[8];
    Node *nodes;        /* 0x14 */
    V3 target;          /* 0x18 */
    s32 state;          /* 0x24 */
    char p28[0x58];
} Rope;

typedef struct Clip { s32 f0; s32 frames; } Clip;
typedef struct Track {
    Clip *clip;         /* 0x00 */
    char p4[0x14];
    f32 t;              /* 0x18 */
    char p1C[4];
} Track;

typedef struct Anim {
    s32 f0;
    s8 n;               /* 0x04 */
    char p5;
    u16 flags;          /* 0x06 */
    Track tracks[1];    /* 0x08 */
} Anim;

typedef struct V2 { f32 x, y; } V2;

typedef struct Actor {
    void *vt;           /* 0x000 */
    s16 ang;            /* 0x004 */
    char p6[0xA];
    u8 f10;             /* 0x010 */
    char p11[7];
    V2 half;            /* 0x018 */
    char p20[0xC];
    char *name;         /* 0x02C */
    char p30[0x3C];
    s32 f6C;            /* 0x06C */
    char p70[0x38];
    Anim anim;          /* 0x0A8 */
    char pD0[0x190];
    void **bank;        /* 0x260 */
    char p264[0x178];
    s32 f3DC;           /* 0x3DC */
} Actor;

/* SpellGrappleClaw. */
typedef struct Claw {
    s32 f0;
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    char *power;        /* 0x0C */
    Actor *owner;       /* 0x10 */
    s32 f14;
    s32 kind;           /* 0x18 */
    s32 f1C;
    s32 timer;          /* 0x20 */
    char p24[8];
    VE *vt;             /* 0x2C */
    void *model;        /* 0x30 */
    void *chain;        /* 0x34 */
    f32 delay;          /* 0x38 */
    s32 end;            /* 0x3C */
    s32 state;          /* 0x40 */
    Actor *target;      /* 0x44 */
    V3 pos;             /* 0x48 */
    Rope rope;          /* 0x54 */
    s32 trail;          /* 0xD4 */
    s32 flying;         /* 0xD8 */
    s32 fired;          /* 0xDC */
    s32 fE0;
    Clip *clip;         /* 0xE4 */
    s32 fE8;
    f32 dist;           /* 0xEC */
    s32 fF0;
    s32 tries;          /* 0xF4 */
} Claw;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFVS)(void *, s16);
typedef void (*PFVI)(void *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, função) */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vptr(o, 0x8))
#define ANG(o) vint(o, 0x18)
#define RADIUS(o) vflt(o, 0x28)
#define TALL(o) vflt(o, 0x38)
#define DRAWER(o) vptr(o, 0x138)

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

typedef struct Ray2 { V2 o; V2 d; } Ray2;
typedef struct Circle { V2 c; f32 r; } Circle;
typedef struct Box { V2 c; V2 half; V2 ax; V2 ay; f32 r; } Box;
typedef struct Ref { struct Ref *next; char p4[8]; Actor *w; } Ref;
typedef struct List { Ref *head; s32 pad[3]; } List; /* ocupa 16 bytes na pilha */

extern short FUN_00142d70(f32 y, f32 x);
#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, List *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern s32 FUN_001457f8(Ray2 *, Box *, f32 *, V2 *, V2 *);
extern s32 FUN_00145630(Ray2 *, Circle *, f32 *);
#ifdef __mips__
extern s32 FUN_00188228(f32, V3 *, V3 *, s32, V3 *, f32 *);
#else
extern s32 FUN_00188228(V3 *, V3 *, s32, V3 *, f32 *, f32);
#endif
extern s32 lib_fixunssfsi(f32);
extern void list_free_all(List *);

static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v2_ref(V2 *v, f32 *x, f32 *y) { v2_set(v, *x, *y); }
static inline void v2_mul(V2 *r, V2 *a, f32 s) { v2_set(r, a->x * s, a->y * s); }
static inline void v2_add(V2 *r, V2 *a, V2 *b) { v2_set(r, a->x + b->x, a->y + b->y); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

/* 1/sqrt(x) aproximado, pelos bits do float; em duas partes porque o original atualiza o resultado no meio. */
static inline f32 float_bits(f32 x)
{
    u32 bits = *(u32 *)&x;

    return (f32)bits;
}
static inline f32 v3_bits(V3 *v) { return float_bits(v->x * v->x + v->y * v->y + v->z * v->z); }
static inline f32 invsqrt_bits(f32 b)
{
    s32 k = lib_fixunssfsi(b * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm_bits(V3 *out, V3 *v, f32 b)
{
    f32 s = invsqrt_bits(b);

    v3_scale(v, s);
    *out = *v;
}
static inline void list_free(List *l) { list_free_all(l); }

static inline void circle_init(Circle *c, V2 *p, f32 r) { c->c = *p; c->r = r; }
static inline void box_init(Box *b, V2 *c, V2 *h, f32 r, s32 ang, V2 *t)
{
    f32 s, k;

    b->c = *c;
    b->half = *h;
    b->r = r;
    s = FUN_00142c98(ang);
    k = FUN_00142d50(ang);
    v2_set(t, -k, s);
    b->ax = *t;
    v2_set(t, s, k);
    b->ay = *t;
}

s32 FUN_001873e0(V3 *pos, V3 *dir, s64 flags, f32 *outDist, V3 *outN, Actor **outObj, f32 radius, f32 h)
{
    V3 n;
    List list;
    /* blocos irmãos dividem estas vagas da pilha */
    union { V3 v; V2 t; Circle c; } a;
    Ray2 ray;
    union { V3 v; V2 t; } b;
    union { Box box; struct { V3 v; s32 pad; V3 d; } s; } c;
    V2 t;
    f32 tBox;
    f32 tCirc;
    f32 best = 999999.0f;
    s32 result = 0;

    v3_set(&n, 0.0f, 0.0f, 0.0f);
    if (dir->x * dir->x + dir->y * dir->y + dir->z * dir->z > 0.001f) {
        s32 found;
        s32 kind;
        Ref *r;

        list.head = 0;
        a.v = *pos;
#ifdef __mips__
        FUN_00322300(&a.v, FUN_00142d70(dir->y, dir->x), 3000.0f, 180.0f, flags, &list, 0, 0.0f, 1);
#else
        FUN_00322300(&a.v, FUN_00142d70(dir->y, dir->x), flags, &list, 0, 1, 3000.0f, 180.0f, 0.0f);
#endif
        found = 0;
        r = list.head;
        v2_set(&a.t, 0.0f, 0.0f);
        v2_set(&b.t, 0.0f, 0.0f);
        ray.o = a.t;
        ray.d = b.t;
        v2_set(&b.t, pos->x, pos->y);
        ray.o = b.t;
        v2_set(&b.t, dir->x, dir->y);
        ray.d = b.t;
        for (; r; r = r->next) {
            Actor *o = r->w;
            if (actor_get_flags(o) & 0x2000) {
                f32 rad;
                Ray2 *pr = &ray;

                tBox = -1.0f;
                v2_set(&b.t, 0.0f, 0.0f);
                v2_ref(&a.t, &POS(o)->x, &POS(o)->y);
                rad = RADIUS(o);
                box_init(&c.box, &a.t, &o->half, rad, o->ang, &t);
                FUN_001457f8(pr, &c.box, &tBox, &b.t, 0);
                if (tBox > 0.0f && tBox < best) {
                    best = tBox;
                    found = 1;
                    n.x = b.t.x;
                    n.y = b.t.y;
                }
            } else {
                Ray2 *pr = &ray;
                tCirc = -1.0f;
                v2_ref(&b.t, &POS(o)->x, &POS(o)->y);
                circle_init(&a.c, &b.t, RADIUS(o));
                FUN_00145630(pr, &a.c, &tCirc);
                if (tCirc > 0.0f && tCirc < best) {
                    best = tCirc;
                    found = 1;
                    v2_mul(&b.t, &ray.d, best);
                    v2_add(&a.t, &ray.o, &b.t);
                    n.x = a.t.x - POS(o)->x;
                    n.y = a.t.y - POS(o)->y;
                }
            }
            if (found) {
                if (pos->z - h > POS(o)->z + TALL(o) || pos->z + h < POS(o)->z) {
                    found = 0;
                } else {
                    if (outObj)
                        *outObj = o;
                    break;
                }
            }
        }
        if (!found)
            best = 500.0f;
        kind = 1;
        if (flags & 0x100000)
            kind = 5;
        else if (!(flags & ((s64)0x8000 << 18)))
            kind = 3;
        a.v = *pos;
        v3_mul(&c.s.v, dir, best);
        v3_set(&b.v, 0.0f, 0.0f, 0.0f);
#ifdef __mips__
        if (FUN_00188228(radius, &a.v, &c.s.v, kind, &b.v, 0)) {
#else
        if (FUN_00188228(&a.v, &c.s.v, kind, &b.v, 0, radius)) {
#endif
            V3 *pn;
            f32 bits;

            v3_sub(&c.s.d, &a.v, pos);
            best = v3_len(&c.s.d);
            n = b.v;
            pn = &n;
            bits = v3_bits(pn);
            result = 1;
            v3_norm_bits(&c.s.d, pn, bits);
            if (outObj)
                *outObj = 0;
        }
        if (!result && found) {
            V3 *pn = &n;
            f32 bits = v3_bits(pn);

            result |= 2;
            v3_norm_bits(&c.s.v, pn, bits);
        }
        list_free(&list);
    }
    if (result) {
        if (outDist)
            *outDist = best;
        if (outN)
            *outN = n;
    }
    return result;
}
