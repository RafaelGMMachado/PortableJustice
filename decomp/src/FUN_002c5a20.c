#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    char *vt;
    char pad4[0x58];
    s32 x5C;            /* 0x5C */
} Obj;
typedef struct Self {
    char pad0[0x4D4];
    s32 cur;            /* 0x4D4 */
    char pad4D8[0x14];
    Obj *items[4];      /* 0x4EC */
} Self;

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern u32 actor_get_flags(Obj *);
extern s32 FUN_00163408(f32, f32, Obj *, Obj *, u32, s32, f32 *, s32 *, V3 *);

static inline V3 *vpos(Obj *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* Aplica o efeito nos objetos próximos que estão acima. Nomes são hipóteses. */
void FUN_002c5a20(Self *self)
{
    if (self->items[self->cur] && !self->items[self->cur]->x5C) {
        s64 mask = ((s64)0x9002 << 22) | 0x200;
        V3 lo, hi, r;
        Obj *list[32];
        s32 i;

        FUN_00181bb8(&mask);
        {
            V3 *pos = vpos(self->items[self->cur]);

            v3_set(&hi, 400.0f, 400.0f, 400.0f);
            v3_sub(&lo, pos, &hi);
        }
        {
            V3 *pos = vpos(self->items[self->cur]);

            v3_set(&r, 400.0f, 400.0f, 400.0f);
            v3_add(&hi, pos, &r);
        }
        FUN_00182890(&lo, &hi, list, 0x20);
        FUN_00181bd0();
        for (i = 0; list[i]; i++) {
            Obj *o = list[i];

            if (o != (Obj *)self && !(actor_get_flags(o) & 0x800000)) {
                V3 *a = vpos(o);
                V3 *b = vpos(self->items[self->cur]);

                if (a->y - b->y > 12.0f)
                    FUN_00163408(1500.0f, 1500.0f, o, self->items[self->cur], 0x40000020, 0, 0, 0, 0);
            }
        }
    }
}
