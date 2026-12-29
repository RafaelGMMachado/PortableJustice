#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));
struct VEnt { short delta; short index; void *fn; };
struct Obj { struct VEnt *vt; };
struct Self { char pad[4]; struct Obj h; char *vt8; s64 f10; };
extern char D_003B5218[], D_003B57D8[];
extern struct Obj *handle_target(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void ScriptFunction_destroy(void *, s32);
extern void Effect_destroy(void *, s32);
extern void FUN_0017b3b0(void *);
typedef struct Obj *(*Fn0)(void *);
typedef void (*Fn1)(void *, void *);

void EffectCharmed_destroy(char *self, s32 flags)
{
    char *h = self + 4;
    char *sub = self + 0x18;
    struct Obj *o1, *o2, *o3;
    struct VEnt *e1, *e2, *e3;
    char *th;
    Fn0 f0;
    Fn1 f1;
    s64 f;
    *(char **)(self + 8) = D_003B5218;
    f = (actor_get_flags(handle_target(h)) & (((s64)(s32)0x87FFFFFF << 6) | 0x3F)) | *(s64 *)(self + 0x10);
    FUN_00188fd0(handle_target(h), f);
    o1 = handle_target(h);
    e1 = o1->vt;
    th = (char *)o1 + e1[36].delta;
    f0 = (Fn0)e1[36].fn;
    o2 = f0(th);
    e2 = o2->vt;
    th = (char *)o2 + e2[11].delta;
    f0 = (Fn0)e2[11].fn;
    o3 = f0(th);
    e3 = o3->vt;
    th = (char *)o3 + e3[4].delta;
    f1 = (Fn1)e3[4].fn;
    f1(th, sub);
    *(char **)(sub + 8) = D_003B57D8;
    ScriptFunction_destroy(sub, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
