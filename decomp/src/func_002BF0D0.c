#include "../include/function_names.h"
struct O { char pad[0x210]; int w210; };
void StandardBehavior_v5(struct O *o, int m) { o->w210 |= m; }
