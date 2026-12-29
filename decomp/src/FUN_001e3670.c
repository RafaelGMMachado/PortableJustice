#include "../include/function_names.h"
extern void handle_set(char *, char *);

void StandardPlayerBot_v12(char *o, char *x)
{
    if (x)
        handle_set(o + 0x1EC, x);
}
