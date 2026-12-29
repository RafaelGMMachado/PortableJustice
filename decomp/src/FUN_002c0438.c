#include "../include/function_names.h"
typedef unsigned char u8; typedef int s32;
typedef int s64 __attribute__((mode(DI)));
typedef struct Obj { char pad[0x334]; char state[1]; } Obj;
extern void GameObject_v22(Obj *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern u8 StandardSlave_v4(void *);
extern void StandardSlave_v3(void *, u8);
extern void FUN_00181df0(Obj *);

void ScriptActor_v22(Obj *self)
{
    void *st;

    GameObject_v22(self);
    st = self->state;
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 16));
    StandardSlave_v3(st, StandardSlave_v4(st) & 0xFE);
    StandardSlave_v3(st, StandardSlave_v4(st) | 4);
    FUN_00181df0(self);
}
