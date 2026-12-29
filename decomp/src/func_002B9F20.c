#include "../include/function_names.h"
struct O { char pad[0xa]; short s; };
int StandardAnimation_v7(struct O *o, unsigned short m) { return (o->s & m) != 0; }
