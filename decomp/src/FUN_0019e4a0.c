/* Hypothesis: if the entry at +0x100 is set, copy the int at +0x304 into a byte of
   the record at +0x308 and register it. The `new_var` temp is a permuter find: it
   keeps the int load (lw) instead of the narrowed byte load. */
#include "../include/function_names.h"
struct O { char pad[0x100]; char c100; char pad1[0x203]; int w304; };
struct E { char pad[0x48]; char c48; };
extern int FUN_001e5e50(void *, void *);

int Skill_v2(struct O *o)
{
    int new_var;
    if (o->c100) {
        struct E *e = (struct E *)((char *)o + 0x308);
        new_var = o->w304;
        e->c48 = new_var;
        return FUN_001e5e50(e, &o->c100);
    }
    return 0;
}
