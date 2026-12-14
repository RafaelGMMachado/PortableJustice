#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void (*PFV1)(void *, s32);

extern void *FUN_00380ef8(void *);

void FUN_0019d108(void *a, s32 b)
{
    void *o = FUN_00380ef8(a);

    VCALL1(PFV1, o, 0x10, b);
}
