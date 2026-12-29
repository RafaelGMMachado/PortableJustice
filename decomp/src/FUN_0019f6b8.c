#include "../include/function_names.h"
struct V { short d; short i; void (*fn)(void *, int); };
struct O { char p0[0xC]; int id; char p1[0x1C]; struct V *vt; };
extern void debug_print(int, char *, int, int);
extern char D_003D2FA8[];
extern int D_003F736C;

void Spell_v2(struct O *o)
{
    debug_print(0x40, D_003D2FA8, o->id, D_003F736C);
    if (o != 0) {
        struct V *e = &o->vt[1];
        e->fn((char *)o + e->d, 3);
    }
}
