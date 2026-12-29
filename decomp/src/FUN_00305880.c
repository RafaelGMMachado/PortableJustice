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
    u8 pad0[0x6C];
    void *actor;
    u8 pad70[0xB8 - 0x70];
} Player;

typedef struct {
    u8 pad0[0x21C];
    s32 level;
    u8 pad220[0x474 - 0x220];
    s32 target;
    s32 time;
    s32 active;
} Self;

extern Player D_006C2D60[];
extern s32 D_003F736C;
extern char Breakable_type[];
extern char GameObject_type[];
extern void handle_set(s32 *handle, void *obj);
extern s32 FUN_002cb710(f32 chance);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void FUN_00163408(f32 lo, f32 hi, void *a, void *b, u32 flags, s32 unused, s32 amt, s32 x, s32 dir);

#define VSELF(o, i) ((char *)(o) + (o)->vt[i].delta)

static inline void *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return lib_dynamic_cast(vt->ti, Breakable_type, 1, p + vt->off, GameObject_type, p);
}

typedef f32 (*FFn)(void *);

void boss_Guardian_v26(Self *self, s32 unused, char *obj)
{
    if (obj != 0) {
        Base *c;

        self->time = D_003F736C;
        handle_set(&self->target, obj);
        if (self->active != 0 && FUN_002cb710(0.1f) != 0) {
            s32 i;

            for (i = 0; i < 2; i++) {
                if (obj == D_006C2D60[i].actor) {
                    f32 dmg = (f32)self->level * 100.0f + 600.0f;

                    FUN_00163408(dmg, dmg, obj, self, 0x10000000, 0, 0, 0, 0);
                }
            }
        }
        c = dcast(obj);
        if (c != 0) {
            Base *p = c->vt[41].fn(VSELF(c, 41));
            f32 dmg = ((FFn)p->vt[11].fn)(VSELF(p, 11)) + 10.0f;

            FUN_00163408(dmg, dmg, c, self, 0, 0, 0, 0, 0);
        }
    }
}
