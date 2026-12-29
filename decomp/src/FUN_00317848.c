/* FUN_00317848: move tres particulas ate seus alvos; ao chegar, pega o proximo ponto do caminho e
 * recalcula a velocidade; desenha cada uma e emite o rastro. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct P {
    V3 target;              /* 0x00 */
    V3 pos;                 /* 0x0C */
    V3 vel;                 /* 0x18 */
    s32 idx;                /* 0x24 */
    s32 base;               /* 0x28 */
} P;

typedef struct Obj {
    char pad0[0x148];
    f32 steps;              /* 0x148 */
    char pad14C[0x14];
    P p[3];                 /* 0x160 */
} Obj;

#define ABS absb
extern s32 D_003FAC0C;
extern char D_006CE8F8[];
extern char D_004D5838[];
extern void FUN_00259670(Obj *, s32, V3 *);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern void particle_add(void *, V3 *, void *, f32);

static inline void v3add(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline void v3set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3scale(V3 *r, V3 *a, f32 s)
{
    v3set(r, a->x * s, a->y * s, a->z * s);
}

#ifdef __mips__
static inline f32 absb(f32 x) { f32 r = x; __asm__("abs.s %0,%0" : "=f"(r) : "0"(r)); return r; }
static inline f32 absa(f32 x) { f32 r; __asm__("abs.s %0,%1" : "=f"(r) : "f"(x)); return r; }
#else
static inline f32 absb(f32 x) { return __builtin_fabsf(x); }
static inline f32 absa(f32 x) { return __builtin_fabsf(x); }
#endif
static inline s32 perto(V3 *d, f32 e) { return ABS(d->x) < e && ABS(d->y) < e && ABS(d->z) < e; }
static inline void anda(P *q, f32 s) { V3 vel, diff; v3sub(&diff, &q->target, &q->pos); v3scale(&vel, &diff, s); q->vel = vel; }
typedef struct E44 { s32 v; char p[40]; } E44;
static inline s32 *at(s32 *b, s32 i) { return (s32 *)((char *)b + i * 44); }
static inline s32 *at2(E44 *b, s32 i) { return &b[i].v; }
static inline s32 *at3(E44 *b, s32 i) { return &(b + i)->v; }
#define ADDR(a, b) ((__SIZE_TYPE__)(a) + (__SIZE_TYPE__)(b))
void FUN_00317848(Obj *self)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        V3 d;

        v3add(&self->p[i].pos, &self->p[i].vel);
        v3sub(&d, &self->p[i].target, &self->p[i].pos);
        if (ABS(d.x) < 0.1f && ABS(d.y) < 0.1f && ABS(d.z) < 0.1f) {
            s32 *pi = at(&self->p[0].idx, i); s32 *pb = at(&self->p[0].base, i);

            if (*pi == *pb + 7) {
                *pi = *pb + 1;
                FUN_00259670(self, *pb, &self->p[i].pos);
                FUN_00259670(self, *pi, &self->p[i].target);
            } else {
                *pi = *pi + 1;
                FUN_00259670(self, *pi, &self->p[i].target);
            }
            { Obj *o = (Obj *)ADDR(self, i * 44); V3 vel, diff; f32 k = 1.0f / (s32)self->steps; V3 *a = &o->p[0].target; V3 *b = &o->p[0].pos; v3sub(&diff, a, b); v3scale(&vel, &diff, k); o->p[0].vel = vel; }


        }
        {
            V3 tmp; Obj *q = (Obj *)ADDR(i * 44, self); tmp = q->p[0].pos; 

            face_sprite_add(&tmp, 2.0f, 4000.0f, 0xFF, 0xFF, 0xFF, 0xC8, D_003FAC0C, 0, 2);
        }
        particle_add(D_006CE8F8, &self->p[i].pos, D_004D5838, 0.0f);
    }
}
