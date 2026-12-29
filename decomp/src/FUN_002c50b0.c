#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void *, s32);
} VEnt;

typedef struct Child {
    VEnt *vt;
} Child;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    char *vt;          /* 0x0 */
    u8 pad4[0x484];
    Child *child;      /* 0x488 */
    u8 pad48C[0x70];
    Handle h[6];       /* 0x4FC */
    u8 pad514[0x114];
    s32 f628;          /* 0x628 */
} Obj;

typedef struct Glob {
    u8 pad0[0xF8];
    s32 fF8;
} Glob;

extern char D_003C3C30[];
extern Glob *D_003FABF8;
extern Handle D_003FBB38;

extern void list_free_all(Handle *);
extern void FUN_001a4038(s32);
extern void ScriptActor_destroy(Obj *, s32);
extern void FUN_0017b3b0(Obj *);

static inline void child_delete(Child *c)
{
    if (c) {
        VEnt *e = &c->vt[14];
        e->fn((u8 *)c + e->delta, 3);
    }
}

static inline void handles_dtor(Handle *begin, s32 n)
{
    Handle *p;

    if (begin) {
        p = begin + n;
        while (begin != p) {
            p--;
            list_free_all(p);
        }
    }
}

void boss_BigBrainiac_destroy(Obj *self, s32 flags)
{
    self->vt = D_003C3C30;
    list_free_all(&D_003FBB38);
    child_delete(self->child);
    self->child = 0;
    if (self->f628 >= 0) {
        FUN_001a4038(self->f628);
        self->f628 = -1;
    }
    D_003FABF8->fF8 = 0;
    handles_dtor(self->h, 6);
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
