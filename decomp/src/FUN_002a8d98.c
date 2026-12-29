#include "../include/function_names.h"
#include "../include/common.h"
extern s64 actor_get_flags(int);
int CylindricalForceField_v25(void *ctx, int x) { if (actor_get_flags(x) & ((s64)0x1000000000)) return 1; return 0; }
