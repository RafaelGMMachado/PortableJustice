#include "../include/function_names.h"
struct T { int a, b, c; };
void StandardActivityMetrics_v12(char *o, char *a) { *(struct T *)(o + 0xc) = *(struct T *)a; }
