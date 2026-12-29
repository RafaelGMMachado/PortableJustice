#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Destructor: own vtable, then the base destructor. */
extern char D_003B66C0[];
extern void ThreadSystem_LevelScriptFunction_22_destroy(void *, int);

void LevelScriptThreads_destroy(char *o, int flags)
{
    FLD(void *, o, 0x214) = D_003B66C0;
    ThreadSystem_LevelScriptFunction_22_destroy(o, flags);
}
