#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, s32); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Cor { u8 pad0[0x60]; s32 r, g, b; } Cor;
typedef struct Alvo { u8 pad0[0x60]; u8 hcor[0x58]; s32 on; s32 off; } Alvo;

typedef struct Self {
    s64 state;              /* 0x00 */
    s32 ativo;              /* 0x08 */
    s32 fC;                 /* 0x0C */
    s32 pad10;              /* 0x10 */
    s32 flag14;             /* 0x14 */
    f32 raio;               /* 0x18 */
    s32 pad1C;
    s32 f20;                /* 0x20 */
    u8 pad24[0x10];
    u8 h34[0x48];           /* 0x34 */
    u8 h7C[8];              /* 0x7C */
    u8 h84[4];              /* 0x84 */
} Self;

struct Seed { u32 v; };
extern struct Seed D_003F7278;
extern s32 D_003F9E30;
asm(".extern D_003F9E30, 4");
extern char D_003EB200[];
extern char D_003EB3F8[];
extern V3 D_004D5838;
extern char D_006CE2C8[];

extern void *lump_get_entry(void *, void *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void *handle_target(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_00311d40(Self *);

static inline s32 maior(s32 v, s32 lim) { return v > lim; }
static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3scale(V3 *r, f32 k) { v3set(r, r->x * k, r->y * k, r->z * k); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3mul(V3 *r, V3 a, f32 k) { v3set(r, a.x * k, a.y * k, a.z * k); }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline f32 frand(void) {
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.v >> 16) * (1.0f / 65536.0f);
}

static inline void cor_set(Cor *c, s32 r, s32 g, s32 b) { c->r = r; c->g = g; c->b = b; }

static inline void liga(Self *self) {
    Alvo *a = (Alvo *)handle_target(self->h34);
    Cor *c = (Cor *)handle_target(a->hcor);
    cor_set(c, 1, 1, 1);
    a->on = 1;
    a->off = 0;
}

static inline void reset(Self *self) {
    D_003F9E30 = 0;
    self->fC = 0;
    self->raio = 10.0f;
    self->state = 1;
}

void FUN_00312770(Self *self) {
    s32 a;
    s32 i;

    D_003F9E30++;
    if (maior(D_003F9E30, 0x3C)) {
        if (D_003F9E30 == 0xB4) {
            FUN_001a4640(lump_get_entry(D_003EB200, D_003EB3F8, 1), &D_004D5838, 1.0f);
        }
        if (maior(D_003F9E30, 0xB4)) {
            if (self->ativo != 0) {
                f32 t = (f32)(D_003F9E30 - 0xB4) / 120.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                self->raio = t * 292.0f + 10.0f;
            } else {
                reset(self);
                liga(self);
                return;
            }
        }
        for (a = 0; a < 0xFFFE; a += 0x618) {
            V3 p0, p1, d;
            v3set(&p0, FUN_00142c98(a), FUN_00142d50(a), 0.0f);
            v3set(&p1, FUN_00142c98(a + 0x618), FUN_00142d50(a + 0x618), 0.0f);
            v3scale(&p0, self->raio);
            v3scale(&p1, self->raio);
            v3sub(&d, &p1, &p0);
            for (i = 9; i >= 0; i--) {
                V3 pos, t;
                f32 r1 = frand();
                f32 r2 = frand();
                v3mul(&t, d, r1);
                v3set(&pos, p0.x + t.x, p0.y + t.y, p0.z + t.z + r2 * 120.0f);
                particle_add(D_006CE2C8, &pos, &D_004D5838, 0.0f);
            }
        }
    }
    if (maior(D_003F9E30, 0x168)) {
        reset(self);
        FUN_00311d40(self);
        liga(self);
        if (self->flag14 != 0) {
            Obj *o = (Obj *)handle_target(self->h84);
            VEnt *e = (VEnt *)((u8 *)o->vt + 0x110);
            e->fn((u8 *)o + e->delta, 1);
            self->f20 = 0x1E0;
        } else {
            Obj *o = (Obj *)handle_target(self->h7C);
            VEnt *e = (VEnt *)((u8 *)o->vt + 0x110);
            e->fn((u8 *)o + e->delta, 1);
        }
    }
}
