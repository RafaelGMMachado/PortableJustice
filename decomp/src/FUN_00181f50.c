#include "../include/function_names.h"
asm(".extern D_003F7D91, 1");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VE { s16 d; s16 i; void *f; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })

typedef void *(*PFP)(void *);

extern s64 actor_get_flags(void *);
extern void FUN_00181ce8(void *);
extern void FUN_00181df0(void *);

extern s8 D_003F7D91;
extern s8 D_003FAF64;
extern V3 D_006BC900;
extern V3 D_005CE810[];

s32 FUN_00181f50(void *self, s32 r)
{
    s32 res = 0;
    V3 p = *(V3 *)VCALL(PFP, self, 0x8);

    if (D_003F7D91) {
        f32 dx = p.x - D_006BC900.x;
        f32 dy = p.y - D_006BC900.y;
        f32 dz = p.z - D_006BC900.z;
        if (dx * dx + dy * dy + dz * dz < (f32)(r * r))
            res = 1;
    } else {
        s32 i;
        for (i = 0; i < D_003FAF64; i++) {
            V3 *q = &D_005CE810[i];
            f32 dx = p.x - q->x;
            f32 dy = p.y - q->y;
            f32 dz = p.z - q->z;
            if (dx * dx + dy * dy + dz * dz < (f32)(r * r)) {
                res = 1;
                break;
            }
        }
    }

    if (res) {
        if (!(actor_get_flags(self) & 0x10))
            FUN_00181ce8(self);
    } else if (actor_get_flags(self) & 0x10) {
        FUN_00181df0(self);
    }
    return res;
}
