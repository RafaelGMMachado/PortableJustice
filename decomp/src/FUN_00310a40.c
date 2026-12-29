/* FUN_00310a40: construtor de um gerente de luta: zera o estado, aponta os recursos e cria doze objetos em círculo (raio
 * 302) em volta do centro. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Handle { void *ref; } Handle;
struct Self {
    s64 f0;
    s32 f8, fC, f10, f14;
    f32 f18;
    s32 f1C, f20, f24, f28, f2C;
    Handle h30, h34;
    V3 pos;                 /* 0x38 */
    s32 p44[2];
    void *obj[12];          /* 0x4C */
    Handle h7C, h80, h84;
    V3 v88[3];
    Handle hAC, hB0;
    V3 vB4[2];
    s32 fCC, fD0;
    void *fD4, *fD8;
    s32 fDC;
    void *fE0;
    char *name[8];          /* 0xE4 */
};

extern s16 D_003A9F48[];
extern char D_003EB200[], D_003EB280[], D_003EB290[], D_003EB2A0[], D_003EB2B0[], D_003EB2C0[], D_003EB2D8[];
extern char D_003EB2F0[], D_003EB308[], D_003EB320[], D_003EB330[], D_003EB340[], D_003EB350[];
asm(".extern D_003F9E04, 4");
asm(".extern D_003F9E08, 4");
asm(".extern D_003F9E0C, 4");
asm(".extern D_003F9E10, 4");
asm(".extern D_003F9E14, 4");
extern s32 D_003F9E04, D_003F9E08, D_003F9E0C, D_003F9E10, D_003F9E14;

extern void lump_get(char *);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_0017b380(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void handle_set(Handle *, void *);
extern void *PlanerForceField_construct_002a79c8(void *, void *, V3 *, s32, s32, s32, f32, f32, f32);
extern s32 lib_fixunssfsi(f32);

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
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void v3zero(V3 *v) { v3set(v, 0.0f, 0.0f, 0.0f); }
static inline void hinit(Handle *h) { h->ref = 0; handle_set(h, 0); }
static inline void hclear(Handle *h) { handle_set(h, 0); }
static inline void v3arr(V3 *p, s32 i)
{
    for (; i != -1; i--) {
        v3zero(p);
        p++;
    }
}
#define NORM(n) { v3scale(&n, &n, rsqrt_approx(n.x * n.x + n.y * n.y + n.z * n.z)); l.g = n; }

struct Self *FUN_00310a40(struct Self *self)
{
    struct {
        V3 t0; f32 p0; V3 t1; f32 p1; V3 t2; f32 p2; V3 t3; f32 p3; V3 n[3]; f32 p4[3];
        V3 g;
        f32 p5;
        V3 h;
        f32 p6;
        V3 i;
        f32 p7;
        V3 j;
        f32 p8;
    } l;
    s32 i;

    self->f0 = 1;
    self->f8 = 0;
    self->fC = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->f18 = 10.0f;
    self->f1C = 0;
    self->f20 = -1;
    self->f24 = 0;
    self->f28 = 0;
    self->f2C = 0;
    hinit(&self->h30);
    hinit(&self->h34);
    v3zero(&self->pos);
    hinit(&self->h7C);
    hinit(&self->h80);
    hinit(&self->h84);
    v3arr(self->v88, 2);
    hinit(&self->hAC);
    hinit(&self->hB0);
    v3arr(self->vB4, 1);
    self->fCC = 0;
    self->fD0 = 0;
    self->fE0 = 0;
    self->fDC = -1;
    hclear(&self->h7C);
    hclear(&self->h84);
    hclear(&self->h80);
    D_003F9E08 = 3600;
    D_003F9E04 = 0;
    D_003F9E0C = 2;
    D_003F9E10 = 2;
    D_003F9E14 = 2;
    self->name[0] = D_003EB280;
    self->name[1] = D_003EB290;
    self->name[2] = D_003EB2A0;
    self->name[3] = D_003EB2B0;
    self->name[4] = D_003EB2C0;
    self->name[5] = D_003EB2D8;
    self->name[6] = D_003EB2F0;
    self->name[7] = D_003EB308;
    v3set(&l.t0, 1.0f, 0.0f, 0.0f);
    v3set(&l.t1, 1.0f, 0.5f, 0.0f);
    v3set(&l.t2, 0.5f, 1.0f, 0.0f);
    v3set(&l.t3, 0.0f, 1.0f, 0.0f);
    v3arr(l.n, 2);
    v3add(&l.h, &l.t0, &l.t1);
    v3scale(&l.g, &l.h, 0.5f);
    l.n[0] = l.g;
    v3add(&l.i, &l.t1, &l.t2);
    v3scale(&l.g, &l.i, 0.5f);
    l.n[1] = l.g;
    v3add(&l.h, &l.t2, &l.t3);
    v3scale(&l.g, &l.h, 0.5f);
    l.n[2] = l.g;
    NORM(l.n[0])
    NORM(l.n[1])
    NORM(l.n[2])
    v3scale(&l.h, &l.n[0], 302.0f);
    v3add(&l.g, &self->pos, &l.h);
    for (i = 0; i < 12; i++) {
        void *o;

        v3scale(&l.j, &l.n[i % 3], 302.0f);
        v3add(&l.h, &self->pos, &l.j);
        l.g = l.h;
        if (i == 1 || i == 4 || i == 7 || i == 10)
            o = PlanerForceField_construct_002a79c8(FUN_0017b380(0x78), 0, &l.g, D_003A9F48[i], -1, 0, 360.0f, 78.0f, 16.0f);
        else
            o = PlanerForceField_construct_002a79c8(FUN_0017b380(0x78), 0, &l.g, D_003A9F48[i], -1, 0, 360.0f, 76.0f, 16.0f);
        self->obj[i] = o;
        FUN_00188fd0(self->obj[i], actor_get_flags(self->obj[i]) | 0x4001200);
        if (i % 3 == 2) {
            l.h = l.n[0];
            l.n[0] = l.n[2];
            l.n[2] = l.h;
        }
        if (i == 2 || i == 8) {
            l.n[0].x = -l.n[0].x;
            l.n[1].x = -l.n[1].x;
            l.n[2].x = -l.n[2].x;
        }
        if (i == 5) {
            l.n[0].y = -l.n[0].y;
            l.n[1].y = -l.n[1].y;
            l.n[2].y = -l.n[2].y;
        }
    }
    lump_get(D_003EB320);
    self->fD4 = lump_get_entry(D_003EB320, D_003EB330, 1);
    self->fD8 = lump_get_entry(D_003EB320, D_003EB340, 1);
    self->fE0 = lump_get_entry(D_003EB200, D_003EB350, 1);
    return self;
}
