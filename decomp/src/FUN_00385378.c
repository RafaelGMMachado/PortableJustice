#include "../include/common.h"

typedef struct { u32 a, b; u32 size; u16 step; } Obj;
void FUN_00385320(Obj *, u32);

void FUN_00385378(Obj *o)
{
    FUN_00385320(o, o->step ? o->size + o->step : (o->size < 1000 ? o->size * 2 : o->size + 500));
}
