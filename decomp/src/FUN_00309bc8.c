#include "../include/function_names.h"
#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };
typedef struct Obj { struct VE *vt; } Obj;

typedef Obj *(*GetObj)(void *);
typedef s32 (*GetInt)(void *);
typedef f32 (*GetF)(void *);

#define VENT(o, off) ((struct VE *)((char *)(o)->vt + (off)))

extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, void *);
extern void ScriptActor_v26(Obj *, void *, s32);

static inline Obj *get_obj(Obj *self, s32 off)
{
    struct VE *e = VENT(self, off);
    return ((GetObj)e->f)((char *)self + e->d);
}

static inline f32 damage(Obj *self)
{
    Obj *w = get_obj(self, 0x148);
    struct VE *e = VENT(w, 0x58);
    return ((GetF)e->f)((char *)w + e->d);
}

void boss_WMLeaderCritter_v26(Obj *self, void *a1, s32 a2)
{
    Obj *s = get_obj(self, 0x130);
    struct VE *e = VENT(s, 0x48);

    if (((GetInt)e->f)((char *)s + e->d) != 0 && a2 == 0) {
        f32 lo = damage(self);
        f32 hi = damage(self);

        FUN_00163408(lo, hi, self, self, 0, 0, 0, 0, 0);
    }
    ScriptActor_v26(self, a1, a2);
}
