#include "../include/function_names.h"
typedef struct { char pad[0xAC]; char state; } Inner;
typedef struct { Inner *p; } Obj;
extern char D_003D7D58[];
extern void debug_print(int, char *);
extern void FUN_001d2270(Obj *);

void PlayerStateBlocking_v2(Obj *o)
{
    debug_print(0x40000, D_003D7D58);
    o->p->state = 4;
    FUN_001d2270(o);
}
