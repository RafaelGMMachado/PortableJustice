/* Solta o efeito no dono quando o alvo preso esta longe o bastante. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct { void *p; } Handle;
typedef struct {
    Obj *owner;
    u8 pad4[0x4C];
    s8 state;
} Self;

extern char D_003F8880[];
extern char D_003D7CD0[];
extern Obj *handle_target(Handle *);
extern void *lump_get_entry(const char *, const char *, s32);
extern void FUN_001a43f8(void *, Obj *, f32);

typedef Obj *(*ObjFn)(void *);
typedef Handle *(*HandleFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);

#define VTHIS(o, i) ((char *)(o) + (o)->vt[i].delta)
#define VCALL(T, o, i) (((T)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Self *self)
{
    return VCALL(ObjFn, self->owner, 37);
}

static inline Handle *target(Self *self)
{
    Obj *p = part(self);

    return VCALL(HandleFn, p, 3);
}

static inline f32 size(Obj *o)
{
    return VCALL(FltFn, o, 5);
}

static inline f32 height(Obj *o)
{
    return VCALL(FltFn, o, 7);
}

void FUN_001d15b0(Self *self)
{
    s32 found;
    Obj *p = part(self);

    if (!VCALL(IntFn, p, 7))
        return;
    if (target(self)->p == 0)
        return;
    found = 0;
    if (self->state == 7 && size(handle_target(target(self))) > 48.0f)
        found = 1;
    else if (self->state == 6 && height(handle_target(target(self))) > 36.0f)
        found = 1;
    if (found) {
        void *r = lump_get_entry(D_003F8880, D_003D7CD0, 1);

        if (r)
            FUN_001a43f8(r, self->owner, 1.0f);
    }
}
