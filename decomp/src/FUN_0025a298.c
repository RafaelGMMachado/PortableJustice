/* Hypothesis: singleton fallback. */
#include "../include/function_names.h"
struct Q { char p[0xC]; int fC; };
extern char D_006C7400[];

int handle_target(struct Q **pp)
{
    struct Q *q = *pp;
    if (q)
        return q->fC;
    return (int)D_006C7400;
}
