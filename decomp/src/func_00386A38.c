/* Field setter at +0x534; returns 1. */
#include "../include/function_names.h"
int HUDMessage_v7(char *o, int v)
{
    *(int *)(o + 0x534) = v;
    return 1;
}
