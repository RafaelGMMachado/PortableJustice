#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct {
    s16 delta;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct {
    VEnt *vt;
} Base;

struct VT0 { s16 off; s16 pad; void *ti; };

typedef struct {
    s32 pad0[2];
    f32 dmg;
} Info;

typedef struct {
    s32 pad0;
    Info *info;
    u32 flags;
} Self;

extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);
extern void FUN_001acd30(Base *obj, void *target, void *name);
extern void FUN_00163408(f32 lo, f32 hi, Base *a, char *b, u32 flags, s32 unused, s32 amt, s32 x, s32 dir);
extern char Player_type[];
extern char GameObject_type[];
extern char D_003F9840[];

static inline void *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return lib_dynamic_cast(vt->ti, Player_type, 1, p + vt->off, GameObject_type, p);
}

#define VSELF(o, i) ((char *)(o) + (o)->vt[i].delta)

void PlasmaBoltEffect_v6(Self *self, char *src, Base *obj, s32 a3, s32 t0)
{
    void *h[1];
    void *target;
    u32 flags;

    {
        Base *p = obj->vt[39].fn(VSELF(obj, 39));

        if (p->vt[2].fn(VSELF(p, 2)) != 0) {
            Base *q = obj->vt[39].fn(VSELF(obj, 39));

            q->vt[13].fn(VSELF(q, 13), 0x4000C800);
        }
    }
    flags = (self->flags & 0x100) ? 0x08080880 : 0x08080080;
    h[0] = 0;
    handle_set(h, handle_target(src + 0x5C));
    target = dcast(handle_target(h));
    list_free_all(h);
    if (target != 0) {
        FUN_001acd30(obj, target, D_003F9840);
    }
    FUN_00163408(self->info->dmg, self->info->dmg, obj, src, flags, 0, a3, t0, 0);
}
