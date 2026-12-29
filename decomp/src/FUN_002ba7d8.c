#include "../include/function_names.h"
extern void handle_set(void *, char *);
struct O { char pad[0x14]; int w14; char b18; };
void StandardTarget_v5(struct O *o, char *s)
{
    handle_set((char *)o + 4, s);
    o->b18 = 0;
    o->w14 = 0;
}
