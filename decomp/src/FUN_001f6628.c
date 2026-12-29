/* Efeito preso ao ator do handle: emite no osso e desenha um halo girando. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct { u8 pad0[0xC]; s32 loaded; } Res;
typedef struct { Res *p; } Handle;
typedef struct {
    Handle h;
    u8 r, g, b;
} Self;

extern s32 D_003F736C;
extern s32 D_003FAC28;

extern Obj *handle_target(Handle *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, s32, f32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);

typedef void *(*PtrFn)(void *);
typedef s32 (*IntFn)(void *);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))

static inline s32 is_null(Handle *h)
{
    s32 r = 0;

    if (h->p == 0 || h->p->loaded == 0)
        r = 1;
    return r;
}

static inline Obj *get(Handle *h)
{
    if (is_null(h))
        return 0;
    return handle_target(h);
}

static inline void *call_ptr(Obj *o, s32 i)
{
    return VCALL(PtrFn, o, i);
}

static inline s32 call_int(Obj *o, s32 i)
{
    return VCALL(IntFn, o, i);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_001f6628(Self *self)
{
    if (get(&self->h)) {
        V3 side;
        V3 off;
        void *model;
        V3 pos;

        v3_set(&side, 0.0f, 0.0f, 0.0f);
        side.x = FUN_00142c98(call_int(get(&self->h), 3));
        side.y = FUN_00142d50(call_int(get(&self->h), 3));
        side.z = 0.0f;
        v3_set(&off, 0.0f, 0.0f, 0.0f);
        model = call_ptr(call_ptr(get(&self->h), 39), 2);
        pos = *(V3 *)call_ptr(get(&self->h), 1);
        FUN_0017e2c0(model, &pos, call_int(get(&self->h), 3),
                     call_ptr(call_ptr(call_ptr(get(&self->h), 36), 8), 11), 1, &off, 0, 1.0f);
        face_sprite_add(&off, 0.0f, 6000.0f, self->r, self->g, self->b, 0x40, D_003FAC28,
                     (s16)((f32)(D_003F736C << 9) * 3.0f), 7);
    }
}
