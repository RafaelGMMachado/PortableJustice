#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef s32 (*PFI)();
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL(o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); e_->f(o_ + e_->d); })

typedef struct { f32 x, y, z; } V3;

typedef struct Self {
    s32 f0;
    void *owner;            /* 0x04 */
    char pad8[0x81];
    u8 done;                /* 0x89 */
} Self;

typedef struct Obj { char *vt; } Obj;

void *FUN_0025a298(void *h);
s32 FUN_00196028(void *a, V3 *pos, u16 c, u8 d);
s32 FUN_00196070(void *a, void *target, u16 c, u8 d);

static inline s32 v3_equal(V3 *a, V3 *b)
{
    s32 r = 0;
    if (a->x == b->x && a->y == b->y && a->z == b->z)
        r = 1;
    return r;
}

static inline s32 flags_of(Obj *o) { VE *e = VENT(o, 0x88); return ((PFI)e->f)((char *)o + e->d); }
static inline void set_mask(Obj *o, s32 *m) { if (flags_of(o) & 4) *m = 0x1C; }
static inline void *get_target(Obj *o)
{
    return FUN_0025a298(VCALL(o, 0x30));
}

static inline V3 *target_pos(Obj *o)
{
    void *t = get_target(o);
    return (V3 *)VCALL(t, 0x8);
}

void FUN_002b6938(Self *self, Obj *o)
{
    s32 mask;

    if (self->done != 0)
        return;
    mask = 0;
    self->done = 0xFF;
    set_mask(o, &mask);
    if (v3_equal(target_pos(o), (V3 *)VCALL(o, 0x48))) {
        FUN_00196070(self->owner, get_target(o), mask, 2);
    } else {
        FUN_00196028(self->owner, (V3 *)VCALL(o, 0x48), mask, 2);
    }
}
