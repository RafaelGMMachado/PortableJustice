#include "../include/function_names.h"
struct V { int a, b, c; };

struct V *StandardMaster_v13(struct V *d, char *s)
{
    *d = *(struct V *)(s + 0x7C);
    return d;
}
