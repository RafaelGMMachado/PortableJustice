#include "../include/function_names.h"
extern void StandardModel_v9(void *, int);
struct O { char pad[0x5c]; int w5c; };
void FUN_002b4330(struct O *o)
{
    if (++o->w5c == 3) o->w5c = 0;
    StandardModel_v9((char *)o + 0x278, 1 << o->w5c);
}
