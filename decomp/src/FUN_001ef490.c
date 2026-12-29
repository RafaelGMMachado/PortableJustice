/* FUN_001ef490: Power::EffectFlashEvade: vira o dono para o alvo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Nó de controle do handle; obj é nulo quando o objeto já morreu. */
typedef struct Node { s32 f0, f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

/* Power::EffectFlashEvade */
typedef struct Evade {
    s32 f00;
    Handle owner;           /* 0x04 */
    void *vt;               /* 0x08 */
    s32 f0C;
    Handle target;          /* 0x10 */
    s32 end;                /* 0x14: quadro em que acaba */
    s32 timer;              /* 0x18: quadro em que a animação acaba */
    s32 state;              /* 0x1C */
    V3 from;                /* 0x20 */
    V3 to;                  /* 0x2C */
    void *sound;            /* 0x38 */
    f32 damage;             /* 0x3C */
    s32 lastSound;          /* 0x40: quadro do último som de passo */
} Evade;

extern void *handle_target(Handle *);

extern f32 sqrtf(f32);

extern f32 lib_acosf(f32);

extern void FUN_001ef490(Evade *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void o_set_yaw(void *o, s16 a)
{
    VE *e = VENT(o, 0x20);
    ((void (*)(void *, s16))e->f)((char *)o + e->d, a);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

void FUN_001ef490(Evade *self)
{
    Handle *h = &self->target;

    if (self->target.p) {
        V3 d;
        f32 a;
        s16 yaw;

        v3_sub(&d, o_pos(handle_target(h)), o_pos(handle_target(&self->owner)));
        v3_scale(&d, 1.0f / v3_len(&d));
        a = lib_acosf(d.x);
        if (d.y < 0.0f)
            a = 6.2831855f - a;
        yaw = (s32)(a * 10430.378f);
        o_set_yaw(handle_target(&self->owner), yaw);
    }
}
