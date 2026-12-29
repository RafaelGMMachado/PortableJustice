/* Copies a 256-byte name, terminates it, and refreshes. */
#include "../include/function_names.h"
extern void lib_strncpy(char *, const char *, int);
extern void FUN_0016bef0(char *);

void FUN_0016bf70(char *o, const char *s)
{
    lib_strncpy(o + 0x654, s, 0x100);
    o[0x754] = 0;
    FUN_0016bef0(o);
}
