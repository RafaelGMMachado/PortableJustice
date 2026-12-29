#include "../include/function_names.h"
struct O { char pad[16]; float f; };
void StandardExternalForce_v10(struct O *o, float v) { o->f = v; }
