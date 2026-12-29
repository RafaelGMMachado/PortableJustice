#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;
typedef struct Parte { char pad0[0x44]; s32 f44; } Parte;
typedef struct Self {
    char *vt;               /* 0x00 */
    char pad4[0x54];
    f32 f58;
    f32 f5C;
    s32 f60;
    f32 t0;                 /* 0x64 */
    f32 t1;                 /* 0x68 */
    char pad6C[4];
    f32 t2;                 /* 0x70 */
    s32 cont;               /* 0x74 */
    s32 fim;                /* 0x78 */
    Parte *partes[4];       /* 0x7C */
} Self;

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern u32 actor_get_flags(Obj *);
extern void effect_on_fire_add(Obj *, s32, s32);
extern s32 FUN_002cb710(f32);
extern void FUN_00182110(Self *);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#define ACERTA(a, b, x, y, f) FUN_00163408(a, b, x, y, f, 0, 0, 0, 0)
#else
extern s32 FUN_00163408(f32, f32, Obj *, Obj *, u32, s32, f32 *, s32 *, V3 *);
#define ACERTA(a, b, x, y, f) FUN_00163408(x, y, a, b, f, 0, 0, 0, 0)
#endif

static inline V3 *vpos(Obj *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *d, const V3 *a, const V3 *b) { v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *d, const V3 *a, const V3 *b) { v3_set(d, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline s32 quadros(f32 s) { return (s32)(s * 60.0f); }
static inline f32 lerp(f32 a, f32 b, f32 t) { return t * (b - a) + a; }

void DarkseidFireTower_v23(Self *self)
{
    if (self->cont < quadros(self->t0)) {
        self->f58 = lerp(0.0f, 12.0f, (f32)self->cont / (f32)quadros(self->t0));
    } else if (self->cont < quadros(self->t0 + self->t1)) {
        f32 u;
        if (self->cont == quadros(self->t0)) {
            s32 i;
            for (i = 0; i < 4; i++) {
                self->partes[i]->f44 = 0;
            }
        }
        u = (f32)(self->cont - quadros(self->t0)) / (f32)quadros(self->t1);
        if (u > 0.5f) {
            self->f60 = 1;
        }
        self->f5C = u;
        self->f58 = lerp(12.0f, 150.0f, u);
    } else {
        s32 n = quadros(self->t2);
        s32 ini = self->fim - n;
        if (self->cont >= ini) {
            f32 u = (f32)(self->cont - ini) / (f32)n;
            if (u > 0.5f) {
                self->f60 = 0;
            }
            self->f58 = lerp(150.0f, 0.0f, u);
            self->f5C = 1.0f - u;
        }
    }
    if (self->f60 != 0) {
        s64 mask = ((s64)0xD002 << 22) | 0x200;
        V3 lo, hi, r;
        Obj *list[32];
        s32 i;

        FUN_00181bb8(&mask);
        {
            V3 *pos = vpos((Obj *)self);

            v3_set(&hi, 50.0f, 50.0f, 0.0f);
            v3_sub(&lo, pos, &hi);
        }
        {
            V3 *pos = vpos((Obj *)self);

            v3_set(&r, 50.0f, 50.0f, 150.0f);
            v3_add(&hi, pos, &r);
        }
        FUN_00182890(&lo, &hi, list, 0x20);
        FUN_00181bd0();
        for (i = 0; list[i]; i++) {
            Obj *o = list[i];

            if (!(actor_get_flags(o) & 0x800000) && (actor_get_flags(o) & 0x100000)) {
                effect_on_fire_add(o, 0x3C, 0);
                if (FUN_002cb710(0.25f) != 0) {
                    ACERTA(o, (Obj *)self, 80.0f, 80.0f, 0x30);
                }
            }
        }
    }
    self->cont++;
    if (self->fim < self->cont) {
        FUN_00182110(self);
    }
}
