#include "../include/common.h"

struct VE { s16 d; s16 i; void *f; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL2(T, o, off, x, y) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x, y); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV2)(void *, void *, s32);

typedef struct Rng { u32 seed; } Rng;
extern Rng D_003F7278;

void FUN_0025a108(char *self)
{
    u16 r;

    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    r = (D_003F7278.seed >> 16) % 100;
    if (r < VCALL(PFI, VCALL(PFP, VCALL(PFP, self, 0x120), 0x68), 0xA8)) {
        VCALL2(PFV2, VCALL(PFP, VCALL(PFP, self, 0x120), 0x38), 0x28, self, 0x14);
    }
}
