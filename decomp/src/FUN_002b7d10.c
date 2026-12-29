#include "../include/function_names.h"
struct O { char pad[16]; char f; };
void StandardSlave_v3(struct O *o, int v) { o->f = v; }
