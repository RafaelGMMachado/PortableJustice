#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Self {
    char p0[0x30];
    char **env;
    char p34[0x24];
    s64 flags;
    char p60[0x2C];
    s32 f8C;
    char p90[0x14];
    s32 fA4;
    char pA8[0x10];
    void *fB8;
} Self;

extern void *level_script_get(void);
extern Obj *FUN_00380ef8(void *);
extern char *FUN_00185588(char **env, char *name, s32 idx);
extern char D_003F96E0[];
extern void *handle_target(void *);
extern void FUN_00182110(void *);

static inline Obj *mgr(void)
{
    return FUN_00380ef8(level_script_get());
}

void FUN_00273820(Self *self, void *arg1)
{
    s32 r;

    {
        Obj *o = mgr();
        VE *e = &o->vt[2];
        ((void (*)(void *, void *))e->fn)((char *)o + e->delta, arg1);
    }
    {
        Obj *o = mgr();
        VE *e = &o->vt[3];
        char *p = (char *)o + e->delta;
        char *name = FUN_00185588(self->env, D_003F96E0, 0);
        ((void (*)(void *, void *))e->fn)(p, name);
    }
    {
        Obj *o = mgr();
        VE *e = &o->vt[4];
        r = ((s32 (*)(void *, s32))e->fn)((char *)o + e->delta, self->fA4);
    }
    if (r < 0) {
        self->flags &= ~0x400;
        {
            void **h = &self->fB8;
            if (*h) {
                FUN_00182110(handle_target(h));
            }
        }
    } else {
        self->f8C += (s32)((f32)r / 30.0f * 60.0f);
    }
}
