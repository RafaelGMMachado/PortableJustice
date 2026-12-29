#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Handle { void *ref; } Handle;
typedef struct Self {
    Obj base;
    u8 pad4[0x14C];
    s32 low;
    u8 pad154[4];
    Handle first;
    Handle second;
} Self;

extern char D_006CAF90[];
extern void Breakable_v30(Self *, void *);
extern s64 actor_get_flags(Self *);
extern void FUN_00155788(V3 *, void *, V3 *, f32);
extern void FUN_00297f10(V3 *, f32);
extern Obj *handle_target(Handle *);
extern void FUN_00182110(void *);

typedef Obj *(*GetFn)(void *);
typedef f32 (*FloatFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))
#define GETF(o, i) (((FloatFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline f32 health(Obj *o) { Obj *s = GET(o, 41); return GETF(s, 11); }
static inline f32 max_health(Obj *o) { Obj *s = GET(o, 41); return GETF(s, 9); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void drop(Handle *h)
{
    if (h->ref != 0) {
        FUN_00182110(handle_target(h));
    }
}

void ScientificTank_v30(Self *self, void *hit)
{
    f32 ratio;

    Breakable_v30(self, hit);
    ratio = health(&self->base) / max_health(&self->base);
    if (ratio < 0.1f) {
        self->low = 1;
    }
    if ((actor_get_flags(self) & 0x800000) || ratio <= 0.0f) {
        V3 p;
        V3 dir;

        p = *(V3 *)GET(&self->base, 1);
        v3_set(&dir, 0.0f, 0.0f, 5.0f);
        FUN_00155788(&p, D_006CAF90, &dir, 6.0f);
        p.z += GETF(&self->base, 7) * 0.8f;
        FUN_00297f10(&p, 25.0f);
        drop(&self->first);
        drop(&self->second);
        FUN_00182110(self);
    }
}
