#include "../include/function_names.h"
struct S { char pad[0x18]; unsigned char b18, b19, b1a, b1b, b1c; };
float StandardActivityMetrics_v17(struct S *o) { return (float)o->b1c * 12.0f; }
