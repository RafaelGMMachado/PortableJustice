#include "../include/function_names.h"
struct V3 { float x, y, z; };
struct M { int pad; float w1, w2, w3; };
extern int actor_get_flags(void *);
extern void FUN_00181ce8(void *);

void StandardExternalForce_v6(struct M *m, void *obj, struct V3 *v)
{
    *(struct V3 *)&m->w1 = *v;
    if (m->w1 != 0.0f || m->w2 != 0.0f || m->w3 != 0.0f) {
        if (actor_get_flags(obj) & 0x80)
            FUN_00181ce8(obj);
    }
}
