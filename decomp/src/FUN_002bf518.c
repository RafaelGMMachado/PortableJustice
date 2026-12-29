#include "../include/function_names.h"
struct S { char pad0[40]; float f; };
float StandardModel_v16(struct S *o) { return o->f; }
