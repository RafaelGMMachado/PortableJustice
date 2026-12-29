#include "../include/function_names.h"
typedef signed short s16; typedef signed int s32; typedef float f32;

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct Self {
    s32 until;
    char pad4[8];
    void *res;
    void *voice;
    s32 f14;
} Self;

extern char D_003E9C78[];
extern char D_003E9EA0[];
extern s32 D_003F736C;
extern f32 D_006CDD48[];
void *lump_get_entry(char *, char *, s32);
void *FUN_00108660(void *, s32, f32);
s32 FUN_00106a88(f32, void *, void *, s32);
s32 FUN_001085f8(void *);

typedef Obj *(*GetFn)(void *);

#define VTHIS(o, i) ((void *)((char *)(o) + (o)->vt[i].delta))
#define GET(o, i) (((GetFn)(o)->vt[i].fn)(VTHIS(o, i)))

static inline Obj *part(Obj *o) { Obj *a = GET(o, 36); return GET(a, 8); }
static inline Obj *pos(Obj *o) { Obj *p = part(o); return GET(p, 11); }

void GuardianAttackState_HomingAttack_v2(Self *self, Obj *actor)
{
    self->res = lump_get_entry(D_003E9C78, D_003E9EA0, 1);
    self->voice = FUN_00108660(self->res, 3, D_006CDD48[0]);
    self->f14 = 1;
    FUN_00106a88(0.1f, pos(actor), self->res, 0x804);
    self->until = D_003F736C + FUN_001085f8(self->res);
}
