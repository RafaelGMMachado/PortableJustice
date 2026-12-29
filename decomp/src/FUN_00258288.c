#include "../include/function_names.h"
extern int lib_strcasecmp(char *, int);
extern void FUN_002559c0(void *, int);
extern void FUN_002561a0(void *, int);
extern void FUN_002564f0(void *, int);
extern void FUN_002579d8(void *, int);
extern void FUN_00257b98(void *, int);
extern char D_003F91F8[];
struct S { char pad0[0x2C]; int a; };
void FUN_00258288(struct S *o) {
    if (lib_strcasecmp(D_003F91F8, o->a) != 0) {
        FUN_002564f0(o, o->a);
        FUN_00257b98(o, o->a);
        FUN_002579d8(o, o->a);
        FUN_002559c0(o, o->a);
        FUN_002561a0(o, o->a);
    }
}
