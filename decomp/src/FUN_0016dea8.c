#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Copies a name, frees the old handle and clears it. */
extern void lib_strncpy(char *, const char *, int);
extern void FUN_0017c7e8(void *);

void HUDBriefMessage_v19(char *o, const char *s)
{
    lib_strncpy(o + 0x654, s, 0x100);
    o[0x754] = 0;
    FUN_0017c7e8(FLD(void *, o, 0x650));
    FLD(void *, o, 0x650) = 0;
}
