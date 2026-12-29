/* Hypothesis: forwards this+0x120. */
#include "../include/function_names.h"
extern void handle_set(void *, char *);

void FUN_00205cd8(char *o, char *s)
{
    handle_set(o + 0x120, s);
}
