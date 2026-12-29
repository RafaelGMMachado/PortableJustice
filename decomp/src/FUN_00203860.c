#include "../include/function_names.h"
typedef struct { int a, b, c; } V3;
typedef struct { char pad[0x30]; int mode; } Obj;
extern void FUN_00203ed0();
extern void weapon_charged_attack_update();

void SpellSuperPunch_v4(Obj *o, V3 *p)
{
    V3 v = *p;
    
    switch (o->mode) {
    case 0:
        FUN_00203ed0(o);
        break;
    case 1:
        weapon_charged_attack_update(o);
        break;
    }
}
