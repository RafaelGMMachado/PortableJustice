#include "../include/function_names.h"
struct V { int a, b, c; };

void StandardMaster_v14(char *o, struct V *p)
{
    struct V v = *p;
    *(struct V *)(o + 0x7C) = v;
}
