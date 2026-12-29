#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { VEnt *vt; } Base;
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } Obj;
typedef struct { Obj *p; } Handle;

typedef void *(*GetFn)(void *);
typedef V3 *(*GetPosFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef s32 (*IntFn)(void *);

extern Base *handle_target(Handle *);
extern s32 FUN_00259378(void *, BYREF(V3), s16, s16, f32, f32);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define SELFP(o, e) ((char *)(o) + (e)->d)

static inline Base *vget(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return (Base *)((GetFn)e->f)(SELFP(o, e));
}

static inline f32 vfloat(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((FloatFn)e->f)(SELFP(o, e));
}

static inline s32 vint(Base *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((IntFn)e->f)(SELFP(o, e));
}

static inline V3 *vpos(Base *o)
{
    VEnt *e = VENT(o, 0x8);
    return ((GetPosFn)e->f)(SELFP(o, e));
}

static inline s32 has_fc(Obj *o)
{
    return o && o->fC;
}

/* O alvo do handle esta dentro do arco (altura e angulo) do ator? (nomes sao hipoteses) */
s32 FUN_00259c60(Base *self, f32 len, f32 arc, f32 height, f32 size)
{
    V3 pos;
    s16 cone;
    f32 z;
    Handle *h;

    pos = *vpos(self);
    cone = (s16)(arc * 65535.0f / 360.0f * 0.5f);
    z = pos.z + height;
    size *= 0.5f;
    height = z + size;
    size = z - size;
    h = (Handle *)vget(vget(vget(vget(self, 0x120), 0x48), 0x30), 0x30);
    if (has_fc(h->p)) {
        Base *t = handle_target(h);
        f32 tz = vpos(t)->z;
        f32 top = tz + vfloat(t, 0x38);

        if (tz < height && size < top) {
            f32 r = vfloat(self, 0x28);

            if (FUN_00259378(t, BYREF_ARG(pos), vint(self, 0x18), cone, r, r + len))
                return 1;
        }
    }
    return 0;
}
