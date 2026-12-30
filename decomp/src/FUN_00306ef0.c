#include "../include/function_names.h"
#include "../include/target_mask.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef V3 *(*PosFn)(void *);
typedef void *(*PtrFn)(void *);
typedef f32 (*FloatFn)(void *);

typedef struct Res {
    u8 pad0[0xC];
    void *fC;
} Res;

typedef struct Handle {
    Res *p;
    s32 pad[1];
} Handle;

typedef struct Self {
    s32 f0;
    Handle h;
} Self;

#ifdef __mips__
extern void FUN_00322300(V3 *, void *, s64, Handle *, s32, s32, f32, f32, f32);
#else
extern void FUN_00322300(V3 *, void *, TargetMask, Handle *, s32, s32, f32, f32, f32);
#endif
extern void handle_set(Handle *, void *);
extern void list_free_all(Handle *);

static inline V3 *get_pos(Base *o) { return ((PosFn)o->vt[1].f)((u8 *)o + o->vt[1].d); }
static inline void *get_dir(Base *o) { return ((PtrFn)o->vt[3].f)((u8 *)o + o->vt[3].d); }
static inline f32 get_height(Base *o) { return ((FloatFn)o->vt[5].f)((u8 *)o + o->vt[5].d); }

void FUN_00306ef0(Self *self, Base *actor)
{
    Handle hit;
    V3 pos;
    void *dir;

    hit.p = 0;
    pos = *get_pos(actor);
    dir = get_dir(actor);
    FUN_00322300(&pos, dir, ((s64)0x8000) << 20, &hit, 0, 1, get_height(actor) + 84.0f, 110.0f, 0.0f);
    if (hit.p)
        handle_set(&self->h, hit.p->fC);
    list_free_all(&hit);
}
