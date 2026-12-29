/* FUN_00126fd8: efeito em area ao redor do objeto; com kind -1 empurra os alvos, senao aplica
 * o dano do tipo kind (poupando o dono). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct P3 { V2 xy; f32 z; } P3;

typedef struct Obj {
    s32 f0;
    s32 owner;              /* 0x04: handle */
    char p8[0x38];
    V3 pos;                 /* 0x40 */
} Obj;

typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;

extern void *handle_target(void *h);
extern s64 actor_get_flags(void *);
extern void FUN_00181bb8(u64 *mask);
extern void FUN_00182890(V3 *lo, V3 *hi, void **list, s32 max);
extern void FUN_00181bd0(void);
extern s32 FUN_00144a68(P3 *a, P3 *b, V2 *out);
extern void FUN_00186828(void *, V3 *, s32, s32, s32, s32);
extern void FUN_00163408(f32, f32, void *, void *, s32, s32, s32, s32, s32);

static inline V2 *pos_of(void *o)
{
    VPtr *e = (VPtr *)(*(char **)o + 8);

    return (V2 *)e->fn((char *)o + e->delta);
}

static inline f32 top_of(void *o)
{
    VFlt *e = (VFlt *)(*(char **)o + 0x28);

    return e->fn((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v2_set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

static inline void p3_set(P3 *r, V2 *xy, f32 z)
{
    r->xy = *xy;
    r->z = z;
}

void FUN_00126fd8(Obj *self, s32 kind, f32 radius, f32 p1, f32 p2)
{
    V3 lo;
    V3 hi;
    V3 dir;             /* meia-caixa extra e, depois, direcao do empurrao */
    void *list[32];
    s32 i;

    {
        u64 mask = (actor_get_flags(handle_target(&self->owner)) & ((u64)0xF000 << 21))
                   | (((u64)0x9002 << 22) | 0x200);

        FUN_00181bb8(&mask);
    }
    v3_set(&hi, radius, radius, radius);
    v3_sub(&lo, &self->pos, &hi);
    v3_set(&dir, radius, radius, radius);
    v3_add(&hi, &self->pos, &dir);
    FUN_00182890(&lo, &hi, list, 32);
    FUN_00181bd0();
    for (i = 0; list[i] != 0; i++) {
        if (kind == -1) {
            P3 a;
            V2 at;
            P3 b;
            V2 from;
            V2 *q;

            v2_set((V2 *)&dir, 0.0f, 0.0f);
            q = pos_of(list[i]);
            v2_set(&at, q->x, pos_of(list[i])->y);
            p3_set(&a, &at, top_of(list[i]));
            v2_set(&from, self->pos.x, self->pos.y);
            p3_set(&b, &from, radius);
            if (FUN_00144a68(&a, &b, (V2 *)&dir)) {
                V3 vel;
                V3 w;

                v3_set(&w, dir.x, dir.y, 0.0f);
                v3_set(&vel, w.x * 60.0f, w.y * 60.0f, w.z);
                FUN_00186828(list[i], &vel, 0, 0, 0, 0);
            }
        } else if (list[i] != handle_target(&self->owner)) {
            FUN_00163408(p1, p2, list[i], handle_target(&self->owner), kind, 0, 0, 0, 0);
        }
    }
}
