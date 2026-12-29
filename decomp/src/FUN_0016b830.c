#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Logs one object. */
extern char D_003CF978[];
extern int D_003F736C;
extern void debug_print(int, const char *, int, int, void *);

void HUDMessage_v18(char *a)
{
    debug_print(0x800000, D_003CF978, D_003F736C, FLD(int, a, 0x52C), a);
}
