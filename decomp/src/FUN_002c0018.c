/* Builds object o: copies the 12-byte vector *v to a local, calls base init, sets vtable, calls subobject inits. */
#include "../include/function_names.h"
struct V { int a; int b; int c; };
struct O { char *vt; char pad[0x54]; };
extern char D_003C2E10[];
extern void GameObject_construct_00188550(struct O *, int, struct V *, int);
extern void StandardModel_construct_002bf378(void *);
extern void StandardEffects_construct_002bf958(void *);
extern void FUN_00181e88(struct O *);
extern void FUN_00258288(struct O *);

struct O *ModelEffectActor_construct(struct O *o, int a1, struct V *v, int a3)
{
    struct V t = *v;

    GameObject_construct_00188550(o, a1, &t, a3);
    o->vt = D_003C2E10;
    StandardModel_construct_002bf378((char *)o + 0x58);
    StandardEffects_construct_002bf958((char *)o + 0x88);
    FUN_00181e88(o);
    FUN_00258288(o);
    return o;
}
