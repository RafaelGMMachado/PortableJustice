#include "../include/function_names.h"
struct S { char pad[0x18]; unsigned char b18, b19, b1a, b1b, b1c; };
float StandardActivityMetrics_v13(struct S *o)
{
    if (!o->b18) return 6.0f;
    return (float)o->b18 * 12.0f;
}
