#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Constructor: base, then the vtable at 0x214; returns this. */
extern char D_003B66C0[];
extern void ThreadSystem_LevelScriptFunction_22_construct(void *);

void *LevelScriptThreads_construct(char *o)
{
    ThreadSystem_LevelScriptFunction_22_construct(o);
    FLD(void *, o, 0x214) = D_003B66C0;
    return o;
}
