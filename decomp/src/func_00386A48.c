/* Field setter at +0x52C. */
#include "../include/function_names.h"
void HUDMessage_v8(char *o, int v)
{
    *(int *)(o + 0x52C) = v;
}
