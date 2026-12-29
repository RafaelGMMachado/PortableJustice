#include "../include/function_names.h"
struct VT { char p[0x18]; short d; short pad; void (*fn)(char *, int); };

void WMLeaderStateAttack_v4(char *o)
{
    unsigned int idx = *(unsigned int *)(o + 0xB4);
    if (idx < 6) {
        unsigned int off = idx * 4;
        char *sub = *(char **)(o + off + 0x9C);
        struct VT *vt = *(struct VT **)(sub + 0x14);
        vt->fn(sub + vt->d, *(int *)o);
    }
}
