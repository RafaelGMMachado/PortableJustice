#include "../include/function_names.h"
struct S { char pad[4]; unsigned short s4, s6, s8, sa; };
float StandardActivityMetrics_v3(struct S *o) { return o->s4; }
