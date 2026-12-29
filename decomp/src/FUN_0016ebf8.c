#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Copies a name, clears a field and terminates the name. */
extern void lib_strncpy(char *, const char *, int);

void HUDTipMessage_v19(char *o, const char *s)
{
    lib_strncpy(o + 0x6B0, s, 0x100);
    o[0x7B0] = 0;
    FLD(int, o, 0x6AC) = 0;
}
