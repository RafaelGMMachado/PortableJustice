#include "../include/function_names.h"
typedef unsigned int u16;

struct Q { char p[0x58]; u16 f5C; };

extern void *handle_target(void *);
extern struct Q **D_006CA758[];

u16 FUN_002a0df0(int i)
{
    void **h = (void **)&D_006CA758[i];
    char *q;

    if (!*h)
        q = 0;
    else
        q = handle_target(h);
    return (*(u16 *)(q + 0x58)) & 0x1;
}
