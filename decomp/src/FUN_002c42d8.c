#include "../include/function_names.h"
extern void StandardBehavior_destroy(void *, int);
extern char D_003C3DA0[];
struct S { char *vt; };
void boss_BigBrainiacBehavior_destroy(struct S *o, int flags) { o->vt = D_003C3DA0; StandardBehavior_destroy(o, flags); }
