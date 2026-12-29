/* Field setter at +0xC. */
#include "../include/function_names.h"
void GameObject_v8(char *o, float v)
{
    *(float *)(o + 0xC) = v;
}
