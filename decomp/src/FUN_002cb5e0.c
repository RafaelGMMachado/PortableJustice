#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef void *(*PFP)(void *);
typedef void (*PFVF)(void *, f32);

void FUN_002cb5e0(void *o, f32 x)
{
    void *a = VCALL(PFP, o, 0x120);
    void *b = VCALL(PFP, a, 0x68);

    VCALLF(PFVF, b, 0x70, x);
}
