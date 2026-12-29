#include "../include/function_names.h"
struct O { char pad[88]; unsigned short f; };
unsigned short StandardBehaviorThread_v8(struct O *o) { return o->f; }
