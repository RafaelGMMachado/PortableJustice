/* g++ static initializer shape with two objects. */
#include "../include/function_names.h"
struct Obj { int a; };
extern struct Obj D_003FB028;
extern char D_003FB030[];
asm(".extern D_003FB028, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);
extern void ScriptDummy_construct(char *);
extern void ScriptDummy_destroy(char *, int);

void FUN_0019d728(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FB028);
            ScriptDummy_construct(D_003FB030);
        } else {
            ScriptDummy_destroy(D_003FB030, 2);
            FUN_0017c738(&D_003FB028, 2);
        }
    }
}
