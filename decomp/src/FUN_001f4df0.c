/* FUN_001f4df0 (TiaraProjectile): procura o alvo mais perto numa caixa em volta de pos, ou a frente dela,
   virada para dir. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct VT0 { s16 off; s16 pad; void *ti; } VT0;

typedef struct Actor {
    VE *vt;                 /* 0x00 */
    char p04[0x28];
    s32 id;                 /* 0x2C */
} Actor;

extern s32 D_003F736C;
extern struct { s64 v; } D_003F7D88;
extern char D_003D9F68[];

extern void *FUN_00374bec(void *, s32, u32);
extern void FUN_00182890(V3 *, V3 *, Actor **, s32);
extern s64 FUN_00188fc8(void *);
extern s32 FUN_003459c0(f32);
extern void FUN_00380ec0(s32, char *, ...);
extern void *FUN_00346850(void *, void (*)(void), s32, void *, void (*)(void), void *);
extern void FUN_00395500(void);
extern void FUN_003949c0(void);
extern void FUN_00395958(void);
extern void FUN_0039a798(void);
extern void FUN_003887f0(void);

static inline V3 *o_pos(void *p) { VE *e = &((Actor *)p)->vt[1]; return ((V3 *(*)(void *))e->f)((char *)p + e->d); }
static inline f32 o_radius(void *p) { VE *e = &((Actor *)p)->vt[5]; return ((f32 (*)(void *))e->f)((char *)p + e->d); }

/* dynamic_cast, com o teste de nulo do g++ */
#define DCAST(o, t) (((c##t) = (o)) != 0 && FUN_00346850(((VT0 *)(c##t)->vt)->ti, t, 1, (char *)(c##t) + ((VT0 *)(c##t)->vt)->off, FUN_003887f0, (c##t)))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_inc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* raiz inversa aproximada pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = FUN_003459c0((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline void v3_unit(V3 *out, V3 *v)
{
    v3_scale(v, rsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *v;
}

Actor *FUN_001f4df0(Actor *self, V3 *pos, V3 *dir, f32 width, f32 length, s32 ahead)
{
    V3 d;
    V3 n;
    V3 side;
    Actor *list[75];
    V3 lo;
    V3 hi;
    V3 t;
    V3 u;
    V3 w;
    V3 x1;
    V3 x2;
    Actor **p;
    Actor *cFUN_00395500;
    Actor *cFUN_003949c0;
    Actor *cFUN_00395958;
    Actor *cFUN_0039a798;
    Actor *best = 0;
    f32 bestDist = 0.0f;
    s64 old;

    v3_set(&d, 0.0f, 0.0f, 0.0f);
    n = *dir;
    v3_unit(&side, &n);
    v3_set(&side, n.y, -n.x, 0.0f);
    FUN_00374bec(list, 0, sizeof(list));
    v3_set(&lo, 0.0f, 0.0f, 0.0f);
    v3_set(&hi, 0.0f, 0.0f, 0.0f);
    if (ahead == 1) {
        v3_neg(&w, &side);
        v3_mul(&u, &w, width * 0.5f);
        v3_add(&t, pos, &u);
        lo = t;
        v3_mul(&u, &side, width * 0.5f);
        v3_add(&t, pos, &u);
        hi = t;
        v3_mul(&t, &n, length);
        v3_inc(&hi, &t);
    } else {
        v3_mul(&u, &n, length * 0.5f);
        v3_sub(&t, pos, &u);
        lo = t;
        v3_mul(&u, &n, length * 0.5f);
        v3_add(&t, pos, &u);
        hi = t;
        v3_mul(&t, &side, -width * 0.5f);
        v3_inc(&lo, &t);
        v3_mul(&t, &side, width * 0.5f);
        v3_inc(&hi, &t);
    }
    old = D_003F7D88.v;
    D_003F7D88.v = (((s64)0x9002 << 20) | 0x8080) << 2;
    FUN_00182890(&lo, &hi, list, 75);
    /* o do/while mantem a gravacao antes da leitura de list[0]; sem ele ela vai para o delay slot */
    do {
        D_003F7D88.v = old;
    } while (0);
    for (p = list; *p != 0; p++) {
        Actor *o = *p;

        if (o == 0 || o == self)
            continue;
        if (FUN_00188fc8(o) & 0x100000)
            continue;
        if (FUN_00188fc8(o) & 0x800000)
            continue;
        if (FUN_00188fc8(o) & 0x200)
            continue;
        if (DCAST(o, FUN_00395500))
            continue;
        v3_sub(&t, o_pos(o), pos);
        d = t;
        if (ahead == 1 && v3_dot(&d, dir) < 0.0f) {
            FUN_00380ec0(0x800000, D_003D9F68, D_003F736C, o->id);
            continue;
        }
        if (FUN_00188fc8(o) & ((s64)0x8000 << 21)) {
            best = o;
            break;
        }
        if (FUN_00188fc8(o) & ((s64)0x8000 << 20))
            continue;
        if (DCAST(o, FUN_003949c0) || DCAST(o, FUN_00395958) || DCAST(o, FUN_0039a798)) {
            f32 dist;
            f32 r;

            v3_sub(&t, o_pos(o), pos);
            dist = v3_dot(&t, &t);
            r = o_radius(self);
            r = (r + o_radius(o)) * 6.0f;
            if (r * r < dist)
                continue;
            if (best == 0)
                best = o;
            else if (dist < bestDist)
                best = o;
            v3_sub(&t, o_pos(best), pos);
            bestDist = v3_dot(&t, &t);
        }
    }
    return best;
}
