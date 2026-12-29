#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Logs two objects. */
extern char D_003CF920[];
extern int D_003F736C;
extern void debug_print(int, const char *, int, int, void *, int, void *);

void HUDMessage_v17(char *a, char *b)
{
    debug_print(0x800000, D_003CF920, D_003F736C, FLD(int, a, 0x52C), a, FLD(int, b, 0x52C), b);
}
