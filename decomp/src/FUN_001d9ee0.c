#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Ent { f32 a; f32 b; char pad[0x18]; } Ent;

typedef struct Obj {
    char p[0xA8];
    char sub[4];    /* 0xA8 */
    s8 cnt;         /* 0xAC */
    char q[0x13];
    Ent ent[1];     /* 0xC0 */
} Obj;

typedef struct Self { Obj *o; } Self;

extern s32 FUN_001ca4f0(Obj *o);
extern void FUN_00108588(char *p, s32 v);
extern void FUN_001ca520(Obj *o);
extern void FUN_001ca6b8(Obj *o);
extern void FUN_001ca648(Obj *o);
extern void FUN_001cd7e0(Obj *o);

void PlayerStateLanding_v2(Self *self)
{
    s32 i;

    if (FUN_001ca4f0(self->o) == 0)
        FUN_00108588(self->o->sub, -1);
    for (i = 4; self->o->cnt - 1 >= i; i++) {
        self->o->ent[i].a = 1.0f;
        self->o->ent[i].b = -0.083333336f;
    }
    if (FUN_001ca4f0(self->o) == 1)
        FUN_001ca520(self->o);
    else if (FUN_001ca4f0(self->o) == 4)
        FUN_001ca6b8(self->o);
    else
        FUN_001ca648(self->o);
    FUN_001cd7e0(self->o);
}
