/* Same shape as func_001DDC28 (see the caveat there about the unset `v`). */
#include "../include/function_names.h"
struct P { char p[0x3F0]; int f; };
struct O { struct P *p; };

int PlayerBotStateNormal_v5(struct O *o, int b)
{
#ifdef __mips__
    int v;
#else
    int v = 0;
#endif
    if (b == 6) {
        v = o->p->f;
        if (v != 0)
            return 0;
    }
    if (v)
        return 1;
    else
        return 1;
}
