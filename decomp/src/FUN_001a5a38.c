#include "../include/function_names.h"
struct V3 { float x, y, z; };
extern int lump_get_entry(int, int, int);
extern void FUN_001a4640(int, struct V3 *, float);

void FUN_001a5a38(int a0, int a1, struct V3 *p, float f)
{
    struct V3 v = *p;
    FUN_001a4640(lump_get_entry(a0, a1, 1), &v, f);
}
