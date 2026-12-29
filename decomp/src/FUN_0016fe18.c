#include "../include/function_names.h"
#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Destructor: own vtable, then the base destructor. */
extern char D_003B62A8[];
extern void HUDMessage_destroy(char *, int);

void HUDTimerMessage_destroy(char *o, int flags)
{
    FLD(void *, o, 0x64C) = D_003B62A8;
    HUDMessage_destroy(o, flags);
}
