#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *f; } VEnt;
typedef struct { VEnt *vt; } Obj;

typedef struct {
    char pad000[4];
    char h[4];
    VEnt *vt;
    s32 timer;
    s32 keep;
} Self;

extern Obj *handle_target(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00182110(void *);
extern void FUN_00181e88(void *);


static inline Obj *model(Obj *o)
{
    VEnt *e = (VEnt *)((char *)o->vt + 0x138);
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline void set_color(Obj *o, u32 c)
{
    VEnt *e = (VEnt *)((char *)o->vt + 0x58);
    ((void (*)(void *, u32))e->f)((char *)o + e->d, c);
}

s32 EffectFlashFadeActor_v2(Self *self)
{
    Obj *o = handle_target(self->h);

    if (++self->timer < 0x40) {
        Obj *m = model(o);

        set_color(m, (self->timer << 26) | 0xC8C8C8);
        if (self->timer < 0x40 && (actor_get_flags(o) & 0x10) && !(actor_get_flags(o) & 0x200000))
            goto done;
    }
    FUN_00188fd0(o, actor_get_flags(o) | 0x200000);
    if (self->keep)
        FUN_00182110(o);
    else if (!(actor_get_flags(o) & 0x80))
        FUN_00181e88(o);
    if (self) {
        VEnt *e = (VEnt *)((char *)self->vt + 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
done:
    return 1;
}
