/* FUN_0022d7c8 (BarrierWall): contato com um objeto: solta as faiscas e marca a parede com um bit. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Wall Wall;
typedef struct Obj Obj;

extern void FUN_0022d208(Wall *, Obj *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

void BarrierWall_v26(Wall *self, s32 flags, Obj *o)
{
    if ((flags & 2) && o != 0) {
        FUN_0022d208(self, o);
        FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 20));
    }
}
