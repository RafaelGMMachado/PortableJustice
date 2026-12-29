/* FUN_0022d820 (BarrierWall): contato com um objeto que tem o bit de projetil: testa a caixa e solta as faiscas.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Wall Wall;
typedef struct Obj Obj;
typedef struct Hit { s32 a, b; } Hit;

extern void FUN_0022d208(Wall *, Obj *);
extern s32 FUN_00185af8(void *, void *, Hit *);
extern s64 actor_get_flags(void *);

s32 BarrierWall_v25(Wall *self, Obj *o)
{
    if (actor_get_flags(o) & ((s64)0x8000 << 20)) {
        Hit hit;

        hit.a = 0;
        hit.b = 0;
        if (FUN_00185af8(o, self, &hit))
            FUN_0022d208(self, o);
        return 1;
    }
    return 0;
}
