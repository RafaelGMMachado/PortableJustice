#include "../include/function_names.h"
struct VT { char p[0x18]; short d; short pad; void (*fn)(char *, int); };

void TheKeyStateAttack_v2(char *o)
{
    unsigned int idx = *(unsigned int *)(o + 0xF4);
    if (idx < 5) {
        unsigned int off = idx * 4;
        char *sub = *(char **)(o + off + 0xE0);
        struct VT *vt = *(struct VT **)(sub + 8);
        vt->fn(sub + vt->d, *(int *)o);
    }
}
