#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 index; void *fn; } VE;
typedef struct { char *vt; } Obj;

/* Um segmento do feixe: duas pontas, velocidade por passo e os indices dos nos. */
typedef struct {
    V3 a;
    V3 b;
    V3 vel;
    s32 ia;
    s32 ib;
} Seg;

typedef struct {
    void *vt;
    char pad4[0x114];
    s32 f118;
    s32 f11C;
    s32 f120;
    s32 f124;
    s32 f128;
    f32 f12C;
    s32 f130;
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    s32 f144;
    f32 passos;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;
    s32 f15C;
    Seg seg[3];
    char tab[0x30];
    Obj obj214;
} Self;

extern char D_003C6DD0[];
asm(".extern D_003F9E5C, 4");
extern f32 D_003F9E5C[1];
extern char D_003EB750[];
extern char D_003EB7A0[];

extern void Breakable_construct(Self *self, s32 a1, V3 *pos, s32 a3);
extern void FUN_0039eca0(Seg *seg);
extern void lib_memset(void *dst, s32 v, s32 n);
extern void SimpleBehavior_construct(Obj *o, Self *self);
extern f32 FUN_00188c88(Self *self);
extern void FUN_00181ce8(Self *self);
extern void *lump_get_entry(char *a, char *b, s32 c);
extern void FUN_00106a88(f32 t, void *o, void *res, s32 n);
extern void FUN_00259670(Self *self, s32 no, V3 *out);

static inline void v3_set(V3 *o, f32 x, f32 y, f32 z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void v3_sub(V3 *o, const V3 *a, const V3 *b)
{
    v3_set(o, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *o, const V3 *a, f32 s)
{
    v3_set(o, a->x * s, a->y * s, a->z * s);
}

static inline void cp(V3 *q, V3 *v) { *q = *v; }
static inline V3 *ga(Seg *q) { return &q->a; }
static inline V3 *gb(Seg *q) { return &q->b; }
static inline void setia(Seg *q, s32 n) { q->ia = n; }
static inline Seg *sg(Self *s, s32 i) { return &s->seg[i]; }
/* Construtor de um efeito de tres segmentos: zera o estado, sorteia quatro
 * tempos, liga o recurso ao objeto interno e calcula a velocidade por passo. */
Self *boss_DoomsdayCloner_construct(Self *self, s32 a1, const V3 *pos, s32 a3)
{
    V3 p;
    V3 vel;
    V3 diff;
    Seg *s;
    Obj *o;
    Obj *r;
    VE *e;
    void *res;
    void *alvo;
    s32 n;
    s32 j;
    s32 i;

    p = *pos;
    Breakable_construct(self, a1, &p, a3);
    self->vt = D_003C6DD0;
    self->f118 = 1;
    self->f124 = 1;
    self->f12C = 5.0f;
    self->f138 = 2;
    self->f11C = 0;
    self->f120 = 0;
    self->f128 = 0;
    self->f130 = 0;
    self->f134 = 0;
    self->f13C = 0;
    self->f140 = 0;
    self->passos = D_003F9E5C[0];
    self->f15C = 0;
    s = self->seg;
    for (n = 2; n != -1; n--) {
        FUN_0039eca0(s);
        s++;
    }
    lib_memset(self->tab, 0, 0x30);
    SimpleBehavior_construct(&self->obj214, self);
    self->t0 = FUN_00188c88(self) * 10000.0f + 10000.0f;
    self->t1 = FUN_00188c88(self) * 10000.0f + 2500.0f;
    self->t2 = FUN_00188c88(self) * 10000.0f + 5000.0f;
    self->t3 = FUN_00188c88(self) * 10000.0f + 7500.0f;
    self->f144 = 0;
    FUN_00181ce8(self);
    res = lump_get_entry(D_003EB750, D_003EB7A0, 1);
    o = &self->obj214;
    e = (VE *)(o->vt + 0x40);
    r = ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
    e = (VE *)(r->vt + 0x58);
    alvo = ((void *(*)(void *))e->fn)((char *)r + e->delta);
    FUN_00106a88(0.1f, alvo, res, 1);
    j = 0;
    for (i = 0; i < 3; i++) {
        FUN_00259670(self, j, &self->seg[i].b);
        self->seg[i].ib = j;
        FUN_00259670(self, j + 1, &self->seg[i].a);
        self->seg[i].ia = j + 1;
        { Seg *q = ((Self *)((__SIZE_TYPE__)(i * 44) + (__SIZE_TYPE__)self))->seg;
        v3_sub(&diff, &self->seg[i].a, &self->seg[i].b);
        v3_scale(&vel, &diff, 1.0f / (f32)(s32)self->passos);
        self->seg[i].vel = vel; }
        j += 8;
    }
    return self;
}
