#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 {
    f32 x, y;
} V2;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
    char pad4[0x14];
    V2 f18;
} Obj;

typedef struct Shot {
    V2 pos;
    V2 vel;
    V2 side;
    V2 dir;
    f32 speed;
} Shot;

extern s64 actor_get_flags(Obj *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00195238(Shot *, void *, s32);
extern void FUN_00195a90(void *, f32, void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline V2 *GetPos(Obj *o)
{
    VEntry *e = VENT(o, 0x8);
    return ((V2 *(*)(void *))e->f)(THIS(o, e));
}

static inline s32 GetAngle(Obj *o)
{
    VEntry *e = VENT(o, 0x18);
    return ((s32 (*)(void *))e->f)(THIS(o, e));
}

static inline f32 GetSpeed(Obj *o)
{
    VEntry *e = VENT(o, 0x28);
    return ((f32 (*)(void *))e->f)(THIS(o, e));
}

static inline void *GetOwner(Obj *o)
{
    VEntry *e = VENT(o, 0x98);
    return ((void *(*)(void *))e->f)(THIS(o, e));
}

static inline void V2Set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}

static inline void V2Copy(V2 *d, V2 *s)
{
    *d = *s;
}

void FUN_00195e38(Obj *self, s32 arg)
{
    if ((actor_get_flags(self) & 0x2000) != (s64)0) {
        V2 pos;
        Shot shot;
        V2 tmp;
        f32 speed;
        s32 angle;
        f32 c, s;

        V2Set(&pos, 0.0f, 0.0f);
        pos.x = GetPos(self)->x;
        pos.y = GetPos(self)->y;
        speed = GetSpeed(self);
        angle = GetAngle(self);
        V2Copy(&shot.pos, &pos);
        V2Copy(&shot.vel, &self->f18);
        shot.speed = speed;
        c = FUN_00142c98(angle);
        s = FUN_00142d50(angle);
        V2Set(&tmp, -s, c);
        V2Copy(&shot.side, &tmp);
        V2Set(&tmp, c, s);
        V2Copy(&shot.dir, &tmp);
        FUN_00195238(&shot, GetOwner(self), arg);
    } else {
        V2 *p = GetPos(self);
        f32 speed = GetSpeed(self);

        FUN_00195a90(p, speed, GetOwner(self), arg);
    }
}
