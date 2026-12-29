#include "../include/function_names.h"
struct S { char pad[4]; unsigned short s4, s6, s8, sa; };
void StandardActivityMetrics_v6(struct S *o, float x) { o->s6 = (int)x; }
