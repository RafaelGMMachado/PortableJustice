#include "../include/function_names.h"
struct S { char pad[0x18]; unsigned char b18, b19, b1a, b1b, b1c; };
void StandardActivityMetrics_v14(struct S *o, float x) { o->b18 = (int)(x / 12.0f); }
