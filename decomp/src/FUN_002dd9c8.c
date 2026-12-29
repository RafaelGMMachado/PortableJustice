#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;

typedef struct Self {
    Obj base;
    char pad4[0x484];
    s32 state;          /* 0x488 */
    char pad48C[0xC];
    s32 f498;           /* 0x498 */
} Self;

typedef struct Hit {
    char pad0[0x2C];
    char *name;         /* 0x2C */
} Hit;

typedef struct Slot {
    char pad0[0x6C];
    Hit *obj;           /* 0x6C */
    char pad70[0x48];
} Slot;

extern Slot D_006C2D60[];
extern char D_003F9B48[];
extern char D_003E79D0[];
extern char D_003E79E8[];
extern char D_003E7890[];
extern char D_003E78A8[];

extern void ScriptActor_v26(Self *, void *, Hit *);
extern s32 lib_strcasecmp(const char *, const char *);
extern s64 actor_get_flags(void *);
extern s32 FUN_002caf98(Self *, char *);
extern s32 FUN_002cb230(Self *, char *);
extern void FUN_002cae10(Self *, char *);
extern void handle_set(void *, void *);
extern void FUN_002dad58(Self *);
extern void FUN_002da5e8(Self *);
extern s32 FUN_002cb710(f32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, void *);

static inline void *vptr(Obj *o, s32 off) {
    VPtr *e = (VPtr *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

/* Reação a um objeto que atingiu o personagem. Nomes são hipóteses. */
void boss_Darkseid_v26(Self *self, void *arg1, Hit *hit)
{
    s32 i;

    ScriptActor_v26(self, arg1, hit);
    if (hit) {
        if (!lib_strcasecmp(hit->name, D_003F9B48) && (actor_get_flags(hit) & ((s64)0x8000 << 20))) {
            if (self->state == 2 || self->state == 3)
                goto grab;
            if (self->state == 4 && !FUN_002caf98(self, D_003E79D0) && !FUN_002caf98(self, D_003E79E8)) {
                if (FUN_002cb230(self, D_003E7890)) {
                grab:
                    handle_set(vptr((Obj *)vptr((Obj *)vptr((Obj *)vptr(&self->base, 0x120), 0x48), 0x30), 0x30), hit);
                    FUN_002dad58(self);
                } else if (FUN_002cb230(self, D_003E78A8)) {
                    FUN_002cae10(self, D_003E79E8);
                }
            }
        }
        if (hit && (actor_get_flags(hit) & 0x100000) && self->state == 4 && !FUN_002caf98(self, D_003E79D0)
            && !FUN_002caf98(self, D_003E79E8) && FUN_002cb230(self, D_003E7890)) {
            FUN_002da5e8(self);
        }
    }
    if (self->f498 && FUN_002cb710(0.1f)) {
        for (i = 0; i < 2; i++) {
            Hit *o = D_006C2D60[i].obj;

            if (hit && o && hit == o) {
                FUN_00163408(600.0f, 600.0f, hit, self, 0x10000000, 0, 0, 0, 0);
            }
        }
    }
}
