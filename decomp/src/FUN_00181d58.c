#include "../include/function_names.h"
typedef unsigned int u64 __attribute__((mode(DI)));
struct O { char pad[0x24]; int f24; char pad2[0x28]; u64 f50; };
extern int actor_get_flags(struct O *);
extern void FUN_00174ae0(int);
extern void FUN_00174bc8(void *, int *, struct O *);
asm(".extern D_003F7DB4, 4");
extern int D_003F7DB4;
extern int D_005CE840[];

void FUN_00181d58(struct O *o)
{
    if (!(actor_get_flags(o) & 0x100)) {
        if (o->f24)
            FUN_00174ae0(o->f24);
        D_003F7DB4++;
        if (D_003F7DB4 >= 15)
            D_003F7DB4 = 0;
        FUN_00174bc8(D_005CE840 + D_003F7DB4, &o->f24, o);
        o->f50 = (o->f50 & ~0xF0) | 0x20;
    }
}
