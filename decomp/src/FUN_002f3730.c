/* Hypothesis: actor setup; binds the player HUDs, caches the move speed (and 75% of it)
 * and flags the objects found under two names. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    VEnt *vt;              /* 0x000 */
    char pad4[0x498 - 4];
    f32 speed;             /* 0x498 */
    f32 slow;              /* 0x49C */
} Self;

typedef struct Player {
    char pad0[0x6C];
    void *hud;             /* 0x6C */
    char pad70[0xB8 - 0x70];
} Player;

typedef struct Names {
    const char *s[2];
} Names;

typedef Obj *(*GetObj)(void *);
typedef f32 (*GetF)(void *);
typedef void (*Attach)(void *, void *, s32);

extern Player D_006C2D60[];
extern const char *D_003F9C40[];
extern s32 D_003FBD3C;
extern s32 D_003FBD40;
extern void FUN_00139c40(void *);
extern void FUN_0013a498(Self *);
extern void FUN_002cac98(Self *);
extern void FUN_00184458(const char *, void **, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002f38b0(Self *);

static inline Obj *get_obj(void *p, s32 i)
{
    VEnt *e = &((Obj *)p)->vt[i];

    return ((GetObj)e->fn)((char *)p + e->delta);
}

static inline f32 get_f(void *p, s32 i)
{
    VEnt *e = &((Obj *)p)->vt[i];

    return ((GetF)e->fn)((char *)p + e->delta);
}

static inline void attach(Obj *o, s32 i, Self *self)
{
    VEnt *e = &o->vt[i];

    ((Attach)e->fn)((char *)o + e->delta, self, 2);
}

void FUN_002f3730(Self *self)
{
    void *list[0x20];
    Names names;
    f32 v;
    s32 i;

    FUN_00139c40(D_006C2D60[0].hud);
    FUN_00139c40(D_006C2D60[1].hud);
    FUN_0013a498(self);
    {
        Obj *a = get_obj(self, 41);
        v = get_f(a, 11);
    }
    self->speed = v;
    self->slow = v * 0.75f;
    {
        Obj *b = get_obj(self, 36);
        Obj *c = get_obj(b, 7);
        attach(c, 6, self);
    }
    FUN_002cac98(self);
    names = *(Names *)D_003F9C40;
    for (i = 0; i < 2; i++) {
        FUN_00184458(names.s[i], list, 0x20);
        if (list[0] != 0) {
            void **p = list;

            do {
                void *e = *p++;

                FUN_00188fd0(e, actor_get_flags(e) | ((s64)0x8000 << 28));
            } while (*p != 0);
        }
    }
    FUN_002f38b0(self);
    D_003FBD3C = 0;
    D_003FBD40 = 0;
}
