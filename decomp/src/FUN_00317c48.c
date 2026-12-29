#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9E64, 4");

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Self {
    char *vt;
    char pad4[0x12C];
    s32 timer;              /* 0x130 */
    s32 f134;               /* 0x134 */
    char pad138[0xC];
    s32 count;              /* 0x144 */
} Self;

extern char D_003EB750[];
extern char D_003EB7A0[];
extern char D_003EB7B0[];
extern struct { s32 v; } D_003F9E64;

extern void *lump_get_entry(char *a, char *b, s32 c);
extern void FUN_00106a88(f32 t, void *o, void *h, s32 n);

static inline void *vcall(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return e->f((char *)o + e->d);
}

static inline void *target(Self *self)
{
    return vcall(vcall(vcall(self, 0x120), 0x40), 0x58);
}

void FUN_00317c48(Self *self)
{
    if (self->timer == 0xB4) {
        void *h = lump_get_entry(D_003EB750, D_003EB7B0, 1);

        FUN_00106a88(0.1f, target(self), h, 4);
        D_003F9E64.v = 1;
    }
    if (D_003F9E64.v)
        self->count--;
    if (self->timer == 0xFA) {
        void *h = lump_get_entry(D_003EB750, D_003EB7A0, 1);

        FUN_00106a88(0.0f, target(self), h, 3);
        self->f134 = 0;
        self->timer = 0;
        D_003F9E64.v = 0;
        if (self->count)
            self->count = 0;
    }
}
