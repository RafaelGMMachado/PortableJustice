/* FUN_002b39e8: atualiza um efeito de area: escurece os jogadores dentro do raio, controla o som,
 * desenha 4 marcas e um anel de particulas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Obj { VE *vt; } Obj;

typedef struct Player {
    char p0[0x6C];
    Obj *obj[1];           /* 0x6C */
    char p70[0x48];
} Player;

typedef struct Area {
    VE *vt;             /* 0x00 */
    char p4[0x54];
    f32 f58;            /* 0x58 */
    s32 f5C;            /* 0x5C */
    f32 f60;            /* 0x60 */
    s32 f64;            /* 0x64 */
    s32 f68;            /* 0x68 */
    void *snd;          /* 0x6C */
    s32 handle;         /* 0x70 */
} Area;

typedef V3 *(*PFPos)(void *);
typedef Obj *(*PFObj)(void *);
typedef void (*PFF)(void *, f32);
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VCALL(T, o, n) (((T)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d))

extern Player D_006C2D60[];
asm(".extern D_003F736C, 16");
asm(".extern D_003FAC0C, 16");
extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern s32 D_006CB4B8[];

extern void FUN_00181f50(void *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void fade(Obj *o, f32 *v)
{
    Obj *m = VCALL(PFObj, o, 42);
    ((PFF)m->vt[14].f)((char *)m + m->vt[14].d, *v);
}
static inline void fade1(Obj *o)
{
    Obj *m = VCALL(PFObj, o, 42);
    ((PFF)m->vt[14].f)((char *)m + m->vt[14].d, 1.0f);
}
static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }
static inline s32 max2(s32 a, s32 b) { return *imax(&a, &b); }

static inline Obj **row(Obj **p, s32 i) { return (Obj **)((char *)p + i * 0xB8); }
void StasisField_v23(Area *self)
{
    f32 t;
    s32 i;
    s32 n;
    s32 step;
    s32 ang;
    V3 v;
    V3 p;
    V3 pos;

    if (self->f5C == 0)
        return;
    FUN_00181f50(self, 600);
    for (i = 0; i < 2; i++) {
        Player *t = D_006C2D60;
        Obj **po = row(t->obj, i);

        if (*po != 0) {
            V3 *a = VCALL(PFPos, *po, 1);
            V3 *b = VCALL(PFPos, (Obj *)self, 1);
            v3_sub(&v, a, b);
            if (v.x * v.x + v.y * v.y < self->f60 * self->f60)
                fade(*po, &self->f58);
            else
                fade1(*po);
        }
    }
    t = 1.0f - (f32)(D_003F736C - self->f64) / (f32)self->f68;
    if (t <= 0.0f) {
        s32 h = FUN_001a43f8(self->snd, self, 1.0f);

        self->handle = h;
        FUN_001a36b8(h);
        self->f64 = D_003F736C;
    }
    if (t < 0.4f && t != 0.0f) {
        if (self->handle != -1) {
            FUN_001a4038(self->handle);
            self->handle = -1;
        }
    }
    if (t > 0.8f) {
        for (i = 0; i < 4; i++) {
            Obj *m;
            void *h;

            v3_set(&v, 0.0f, 0.0f, 0.0f);
            m = VCALL(PFObj, (Obj *)self, 39);
            h = VCALL(PFP, m, 2);
            p = *VCALL(PFPos, (Obj *)self, 1);
            FUN_0017e2c0(h, BYREF_ARG(p), VCALL(PFI, (Obj *)self, 3), 0, i, &v, 0, 1.0f);
            face_sprite_add(&v, 0.0f, 2000.0f, 0xFF, 0, 0xFF, 0x40, D_003FAC0C, 0, 2);
        }
    }
    t = (1.0f - t) * (self->f60 + 1.0f);
    n = max2(1, (s32)(self->f60 * 6.2831855f + 0.5f));
    step = max2((0xFFFE / n) * 2, 100);
    for (ang = 0; ang <= 0xFFFD; ang += step) {
        v3_set(&v, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
        pos = *VCALL(PFPos, (Obj *)self, 1);
        pos.x += t * v.x;
        pos.y += t * v.y;
        particle_add(D_006CB4B8, &pos, &v, 0.0f);
    }
}
