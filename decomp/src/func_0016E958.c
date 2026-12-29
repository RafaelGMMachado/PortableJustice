#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Field setter that reports success. */
int HUDBriefMessage_v7(char *o, int v)
{
    FLD(int, o, 0x534) = v;
    return 1;
}
