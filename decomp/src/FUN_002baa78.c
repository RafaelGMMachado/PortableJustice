/* FUN_002baa78: atualiza o alvo travado de um controlador de combate (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct Obj Obj;
typedef struct { s16 delta; s16 pad; void *(*fn)(void *); } VFn;
typedef struct { s16 delta; s16 pad; f32 (*fn)(void *); } VFlt;
struct Obj { char *vt; };

typedef struct { char pad0[0xC]; void *obj; } Ref;
typedef struct { Ref *ref; } Handle;

typedef struct {
    s32 f0;
    Handle target;      /* 0x04 */
    char pad08[0x18 - 8];
    u8 mode;            /* 0x18 */
    u16 flags;          /* 0x1A */
} Self;

extern void FUN_00253dd0(Obj *, u8, u16, s64 *, s64 *);
extern Obj *FUN_00253f68(Obj *, s16, s64, s64);
extern s32 FUN_00255798(Obj *, Obj *);
extern Obj *handle_target(Handle *);
extern void handle_set(Handle *, Obj *);
extern s64 actor_get_flags(Obj *);
asm(".extern D_003F736C, 4");
extern s32 D_003F736C;

static inline void *vcall(Obj *o, s32 off) { VFn *e = (VFn *)(o->vt + off); return e->fn((char *)o + e->delta); }
static inline V3 *pos(Obj *o) { return (V3 *)vcall(o, 8); }
static inline f32 radius(Obj *o) { VFlt *e = (VFlt *)(o->vt + 0x28); return e->fn((char *)o + e->delta); }
static inline s32 valid(Handle *h) { return h->ref && h->ref->obj; }
static inline s32 invalid(Handle *h) { return !h->ref || !h->ref->obj; }

void FUN_002baa78(Self *self, Obj *owner, s32 update)
{
    Obj *me;
    V3 p;
    s64 any, all;

    me = (Obj *)vcall((Obj *)vcall(owner, 0x120), 0x68);
    p = *pos(owner);
    any = 0;
    all = 0;
    FUN_00253dd0(owner, self->mode, self->flags, &any, &all);

    if (valid(&self->target)) {
        if (actor_get_flags(handle_target(&self->target)) & all)
            handle_set(&self->target, 0);
        else if ((actor_get_flags(handle_target(&self->target)) & any) != any)
            handle_set(&self->target, 0);
    }

    if (!update)
        return;

    if (valid(&self->target) && self->mode != 2 && self->mode != 0) {
        V3 *q = pos(handle_target(&self->target));
        f32 dx = p.x - q->x;
        f32 dy = p.y - q->y;
        f32 d2 = dx * dx + dy * dy;
        f32 r = radius(me) + radius(handle_target(&self->target));

        if (r * r < d2)
            handle_set(&self->target, 0);
    }

    if ((self->flags & 4) && valid(&self->target)) {
        if (!FUN_00255798(handle_target(&self->target), owner))
            handle_set(&self->target, 0);
    }

    if (!(self->flags & 8)) {
        if (self->mode != 0 && (D_003F736C + (s32)((__PTRDIFF_TYPE__)self >> 4)) % 60 == 0)
            handle_set(&self->target, 0);
    }

    if (self->mode != 0 && invalid(&self->target))
    {
        Obj *n = FUN_00253f68(owner, self->flags, any, all);

        handle_set(&self->target, n);
    }
}
