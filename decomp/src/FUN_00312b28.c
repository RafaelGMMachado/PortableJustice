#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Self {
    char pad0[0x38];
    V3 pos;                 /* 0x38 */
    void *h44;              /* 0x44 */
    void *h48;              /* 0x48 */
} Self;

struct Seed { u32 v; };
extern struct Seed D_003F7278;
extern s32 D_003F9E34;
asm(".extern D_003F9E34, 4");
extern char D_006CE428[];
extern V3 D_004D5838;

extern s32 FUN_0018e238(void *);
extern void *FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018df00(void *, s32, s32, s32, s32);
extern void FUN_0018e058(void *, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3scale2(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z); }
static inline u32 rnd(void) {
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}
static inline u32 rndn(u32 n) { return rnd() % n; }
static inline f32 frand(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }

void FUN_00312b28(Self *self) {
    V3 p;
    V3 dir;
    V3 a;
    V3 b;
    V3 t;
    V3 u;
    V3 w;
    f32 z;
    s32 i;

    p = self->pos;
    if (!FUN_0018e238(self->h44)) {
        self->h44 = FUN_0018de00(3, 1000, 1.0f, 2, 30, 200, 200, 128);
    }
    if (!FUN_0018e238(self->h48)) {
        self->h48 = FUN_0018de00(3, 1000, 1.0f, 2, 30, 200, 200, 128);
    }
    FUN_0018df00(self->h44, 30, 200, 200, 128);
    FUN_0018df00(self->h48, 30, 200, 200, 128);
    D_003F9E34 += 750;
    if (D_003F9E34 > 0xFFFE) {
        D_003F9E34 = 0;
    }
    v3set(&dir, FUN_00142c98(D_003F9E34), FUN_00142d50(D_003F9E34), 0.0f);
    { f32 x, y, bx, by; z = dir.z; x = dir.x * 302.0f; y = dir.y * 302.0f; bx = p.x - x; by = p.y - y;a.z = 450.0f; t.x = x; t.y = y; t.z = z; b.z = z; a.x = bx; a.y = by; b.x = bx; b.y = by; }
    FUN_0018e058(self->h44, &a, &b, 0.25f);
    v3scale(&u, &dir, -302.0f);
    v3sub(&t, &p, &u);
    a = t;
    a.z = 450.0f;
    v3scale(&w, &dir, -302.0f);
    v3sub(&t, &p, &w);
    b = t;
    b.z = z;
    FUN_0018e058(self->h48, &a, &b, 0.25f);
    for (i = 199; i >= 0; i--) {
        V3 q;
        u16 ang = rndn(0xFFFE);
        v3set(&t, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
        v3scale2(&q, &t, 302.0f);
        v3set(&u, p.x - q.x, p.y - q.y, 450.0f - frand() * 450.0f);
        particle_add(D_006CE428, &u, &D_004D5838, q.z);
    }
}
