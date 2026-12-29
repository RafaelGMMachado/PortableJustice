#include "../include/function_names.h"
struct S { char pad0[8]; float f; };
void StandardEffects_v1(struct S *o) { o->f = 1.0f; }
