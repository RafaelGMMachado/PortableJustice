#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

typedef struct Actor {
    VEntry *vt;
    char pad4[0x3DC];
    s32 f3E0;
} Actor;

typedef struct Blink {
    s32 f0;
    /* 0x04 */ s32 handle;
    /* 0x08 */ VEntry *vt;
    /* 0x0C */ union {
        u32 raw;
        struct {
            u32 on : 1;
            u32 count : 4;
            u32 delay : 3;
            u32 hidden : 1;
        } b;
    } u;
} Blink;

extern s32 FUN_00133d80(Blink *);
extern void FUN_00133e90(Blink *);
extern void *handle_target(void *);

static inline Obj *GetObj(Actor *a)
{
    VEntry *e = (VEntry *)((char *)a->vt + 0x138);
    return ((Obj *(*)(void *))e->f)((char *)a + e->d);
}

static inline void SetVisible(Obj *o, s32 v)
{
    VEntry *e = (VEntry *)((char *)o->vt + 0x48);
    ((void (*)(void *, s32))e->f)((char *)o + e->d, v);
}

static inline void DeleteSelf(Blink *p)
{
    if (p) {
        VEntry *e = (VEntry *)((char *)p->vt + 0xA8);
        ((void (*)(void *, s32))e->f)((char *)p + e->d, 3);
    }
}

s32 EffectFlashIdle_v2(Blink *self)
{
    if (self->u.raw & 0x100) {
        Actor *a;

        if (!FUN_00133d80(self))
            return 1;
        a = (Actor *)handle_target(&self->handle);
        SetVisible(GetObj(a), 0);
        a->f3E0 = 0;
        self->u.b.hidden = 0;
        DeleteSelf(self);
        return 0;
    }
    if (FUN_00133d80(self)) {
        ((Actor *)handle_target(&self->handle))->f3E0 = 0;
        DeleteSelf(self);
        return 0;
    }
    if ((u32)self->u.b.delay >= 2) {
        self->u.b.delay--;
        return 1;
    }
    if (!(self->u.raw & 1) || !(self->u.raw & 0x1E)) {
        if ((self->u.raw & 0xE0) == 0x20) {
            DeleteSelf(self);
            return 0;
        }
        self->u.raw |= 0xE0;
        return 1;
    }
    {
        Actor *a = (Actor *)handle_target(&self->handle);
        u32 f = self->u.raw;

        if ((f & 0x1E) == 0x1E) {
            a->f3E0 = 1;
        } else if ((f & 0x1E) == 2) {
            self->u.raw = f | 0x100;
            SetVisible(GetObj(a), 1);
            a->f3E0 = 0;
        }
        FUN_00133e90(self);
        self->u.b.count--;
        return 1;
    }
}
