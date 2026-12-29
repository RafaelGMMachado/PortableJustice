/* Hypothesis: wrapper. */
#include "../include/function_names.h"
extern void Cloth_PS2_v2(void *, int);

void Cloth_Load_v2(void *o, int flags)
{
    Cloth_PS2_v2(o, flags);
}
