/* Hypothesis: FUN_002d4110(self) starts a phase: sets flag bit 39, acts on both players, plays two
   sounds and dispatches on the state at +0x510. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9AC0, 4");
asm(".extern D_003F9AC8, 4");
asm(".extern D_003F9AD8, 4");

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Player {
    char pad0[0x70];
    Obj *obj;                  /* 0x70 */
    char pad74[0xB8 - 0x74];
} Player;

typedef struct Self {
    char pad0[0x494];
    void *f494;                /* 0x494 */
    char pad498[0x510 - 0x498];
    s32 state;                 /* 0x510 */
    char pad514[0x848 - 0x514];
    void *sound;               /* 0x848 */
} Self;

extern Player D_006C2D60[];
extern char *D_003F9AC0;
extern char *D_003F9AC8;
extern char *D_003F9AD8;
extern void FUN_002d3f90(Self *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_001ccca8(s32);
extern void FUN_002a8560(void *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_001a43f8(void *, Self *, f32);
extern void FUN_001a36b8(void *);
extern void FUN_002ce218(Self *, s32);
extern void FUN_002cedd0(Self *, s32);
extern void FUN_002cf648(Self *, s32);
extern void FUN_002d01e0(Self *);

static inline void vcall(Obj *o, s32 n)
{
    o->vt[n].f((char *)o + o->vt[n].d);
}

void FUN_002d4110(Self *self)
{
    s32 i;
    f32 vol;
    void *a;
    void *b;

    FUN_002d3f90(self, 0);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 24));
    for (i = 0; i < 2; i++) {
        if (FUN_001ccca8(i) != 0) {
            vcall(D_006C2D60[i].obj, 7);
        }
    }
    vol = 1.0f;
    FUN_002a8560(self->f494, 0);
    a = lump_get_entry(D_003F9AD8, D_003F9AC8, 1);
    b = lump_get_entry(D_003F9AD8, D_003F9AC0, 1);
    FUN_001a43f8(a, self, vol);
    self->sound = FUN_001a43f8(b, self, vol);
    FUN_001a36b8(self->sound);
    if (self->state == 0) {
        FUN_002ce218(self, 4);
    } else if (self->state == 1) {
        FUN_002cedd0(self, 4);
    } else if (self->state == 2) {
        FUN_002cf648(self, 4);
    } else if (self->state == 3) {
        FUN_002d01e0(self);
    }
}
