/* FUN_001736a8: escolhe as duas luzes mais proximas do ponto e monta no pacote VIF as direcoes e as cores,
 * com a direcional do cenario e a ambiente. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7AF8, 4");
asm(".extern D_003F7B0C, 4");
asm(".extern D_003F7B14, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Pkt { u8 *p; } Pkt;
typedef struct C4 { s16 x, y, z, w; } C4;

typedef struct Light {
    struct Light *next;
    s32 pad4;
    s8 type;
    u8 pad9;
    C4 col;             /* 0x0A */
    u8 pad12[0xA];
    f32 r;              /* 0x1C */
    f32 k;              /* 0x20 */
    u8 pad24[0xC];
    V3 pos;             /* 0x30 */
} Light;

typedef struct Luz { f32 m[3][4]; u32 a, b; C4 c[4]; } Luz;

extern struct { s32 v; } D_003F7AF8;
extern s32 D_003F7AFC, D_003F7B04, D_003F7B0C, D_003F7B14;
extern f32 D_003F7B00;
extern void *D_003F7368;
extern Light *D_0057DF88[];
extern V3 D_005760D8, D_005760E8;
extern f32 D_006BC800[];
extern struct { f32 v; } D_003FADD0, D_003FADD4, D_003FADD8;
extern struct { s16 v; } D_003FADB8, D_003FADBA, D_003FADBC, D_003FADBE;
extern struct { s16 v; } D_003FADC0, D_003FADC2, D_003FADC4, D_003FADC6;
extern struct { s16 v; } D_003FADC8, D_003FADCA, D_003FADCC, D_003FADCE;

extern void FUN_00172090(V3 *, Light **, s32);
extern f32 *FUN_001427d0(V3 *, f32 *, V3 *);
extern f32 visibility_at(void *, V3 *);
extern void *lib_memset(void *, s32, s32);
extern f32 sqrtf(f32);

static inline void put(Pkt *k, u32 v) { *(*(u32 **)&k->p)++ = v; }
static inline void put16(Pkt *k, s16 v) { *(*(s16 **)&k->p)++ = v; }

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }
static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}
static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}
static inline void sub(V3 *r, V3 *a, V3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}
static inline f32 dist2(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return x * x + y * y + z * z;
}

/* Luz no próprio ponto: no EE 1/0 dá o maior float, e zero vezes ele é zero; com infinito daria NaN. */
#ifdef __mips__
#define INVERSE(x) (1.0f / (x))
#else
static inline f32 INVERSE(f32 x) { return x != 0.0f ? 1.0f / x : 3.4028235e38f; }
#endif

/* No EE a struct por valor chega como ponteiro, e quem chama passa um ponteiro; no i386 ela iria na pilha. */
#ifdef __mips__
void FUN_001736a8(Pkt *k, V3 pos)
{
#else
void FUN_001736a8(Pkt *k, V3 *at)
{
    V3 pos = *at;
#endif
    V3 gap;
    Light *sel[2];
    union {
        struct { Light *list[32]; s32 a, key, b; } s;
        V3 d;
    } u;
    V3 *pp = &pos;
    Luz *l;
    C4 *c;
    s32 i, j;
    Light *n;
    f32 (*m)[4];
    f32 scale;

    lib_memset(sel, 0, 8);
    if (!D_003F7B0C) {
        if (D_003F7B14) {
            D_003F7B14 = 0;
            sel[0] = D_0057DF88[0];
            sel[1] = D_0057DF88[1];
        } else {
            Light **list = u.s.list;

            FUN_00172090(&pos, list, 32);
            u.s.a = 0x1000001F;
            u.s.b = 0x1000001F;
            for (j = 0; u.s.list[j]; j++) {
                Light *n = u.s.list[j];
                s32 lo;
                s32 *pa = &u.s.a, *pb = &u.s.b;

                u.s.key = ((s32)(dist2(pp, &n->pos) - n->r * n->r) << 7) | j;
                lo = *imin(pa, &u.s.key);
                u.s.key = *imax(pa, &u.s.key);
                u.s.a = lo;
                lo = *imin(pb, &u.s.key);
                u.s.key = *imax(pb, &u.s.key);
                u.s.b = lo;
            }
            u.s.list[31] = 0;
            sel[0] = u.s.list[u.s.a & 0x1F];
            sel[1] = u.s.list[u.s.b & 0x1F];
        }
    }
    put(k, 0x6C03C000);
    l = (Luz *)k->p;
    k->p += 0x30;
    put(k, 0x14000010);
    put(k, 0x6D058000);
    c = (C4 *)k->p;
    k->p += 0x20;
    put16(k, D_003FADB8.v);
    put16(k, D_003FADBA.v);
    put16(k, D_003FADBC.v);
    put16(k, D_003FADBE.v);
    put(k, 0x14000024);
    m = l->m;
    for (i = 0; i < 2 && (n = sel[i]) != 0; i++) {
        f32 d2, f, s;

        u.d.x = 0;
        u.d.y = 0;
        u.d.z = 0;
        sub(&u.d, &n->pos, pp);
        d2 = u.d.x * u.d.x + u.d.y * u.d.y + u.d.z * u.d.z;
        f = fmin_s(fmax_s((n->r * n->r - d2) * n->k, 0.0f), 1.0f);
        c[i].x = n->col.x * f * D_003FADD0.v;
        c[i].y = n->col.y * f * D_003FADD4.v;
        c[i].z = n->col.z * f * D_003FADD8.v;
        c[i].w = 0;
        s = INVERSE(sqrtf(d2));
        u.d.x *= s;
        u.d.y *= s;
        u.d.z *= s;
        FUN_001427d0(&u.d, D_006BC800, &u.d);
        m[0][i] = u.d.x;
        m[1][i] = u.d.y;
        m[2][i] = -u.d.z;
    }
    for (; i < 2; i++) {
        c[i].x = 0;
        c[i].y = 0;
        c[i].z = 0;
        c[i].w = 0;
        m[0][i] = 0;
        m[1][i] = 0;
        m[2][i] = 0;
    }
    m[0][2] = D_005760E8.x;
    m[1][2] = D_005760E8.y;
    m[2][2] = D_005760E8.z;
    c[2].x = D_003FADC8.v;
    c[2].y = D_003FADCA.v;
    c[2].z = D_003FADCC.v;
    c[2].w = D_003FADCE.v;
    m[0][3] = D_005760D8.x;
    m[1][3] = D_005760D8.y;
    m[2][3] = D_005760D8.z;
    scale = 1.0f;
    if (D_003F7AF8.v) {
        if (!D_003F7AFC)
            scale = (D_003F7368 && !D_003F7B04) ? visibility_at(D_003F7368, pp) : 1.0f;
        else
            scale = D_003F7B00;
    }
    c[3].x = D_003FADC0.v * scale;
    c[3].y = D_003FADC2.v * scale;
    c[3].z = D_003FADC4.v * scale;
    c[3].w = D_003FADC6.v * scale;
}
