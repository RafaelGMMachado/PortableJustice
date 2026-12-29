#include "../include/function_names.h"
struct E { char name[0x20]; int v; };
extern void lib_memset(void *, int, int);
extern void FUN_0019d3c0(struct E *, int);
extern char D_00682340[];

int FUN_0019d620(struct E *list)
{
    struct E *base, *q;

    lib_memset(D_00682340, 0, 0x1000);
    base = list;
    for (q = list; q->name[0] != 0; q++, list++)
        FUN_0019d3c0(q, q->v);
    list++;
    return (char *)list - (char *)base;
}
