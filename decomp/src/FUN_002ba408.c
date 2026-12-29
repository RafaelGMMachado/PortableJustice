#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef s32 (*PFI)();
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL(o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); e_->f(o_ + e_->d); })

typedef struct { f32 x, y, z; } V3;

typedef struct H { char p[0xC]; char *w; } H;

typedef struct Self {
    s32 f0;
    H *target;              /* 0x04 */
    V3 pos;                 /* 0x08 */
    s32 posValid;           /* 0x14 */
    u8 type;                /* 0x18 */
    u8 pad19;
    u16 flags;              /* 0x1A */
    u16 state;              /* 0x1C */
} Self;

asm(".extern D_003F736C, 4");
extern s32 D_003F736C;

void *handle_target(H **h);
void handle_set(H **h, char *s);
V3 FUN_00254d60(void *a, void *b);
void FUN_002baa78(Self *self, void *a, s32 on);
void FUN_002bad78(Self *self, void *a);
void FUN_002baf38(Self *self, void *a);
void FUN_002bb0b0(Self *self, void *a);
void FUN_002bb148(Self *self, void *a);

static inline s32 hvalid(H **h)
{
    return *h && (*h)->w != 0;
}

void StandardTarget_v2(Self *self, void **who, s32 on)
{
    if ((self->flags & 4) && hvalid(&self->target)) {
        void *t = handle_target(&self->target);
        void *a = VCALL(t, 0x130);
        if (VCALL(a, 0x50))
            handle_set(&self->target, 0);
    }
    switch (self->type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        FUN_002baa78(self, *who, on);
        break;
    case 5:
        if (on)
            FUN_002bad78(self, *who);
        break;
    case 0x20:
        if (on)
            FUN_002baf38(self, *who);
        break;
    case 0x21:
        if (on)
            FUN_002bb0b0(self, *who);
        break;
    case 0x40:
    case 0x41:
        if (on)
            FUN_002bb148(self, *who);
        break;
    }
    if (self->state == 8) {
        if (hvalid(&self->target) && (D_003F736C + (s32)((__PTRDIFF_TYPE__)self >> 4)) % 15 == 0) {
            self->pos = FUN_00254d60(*who, handle_target(&self->target));
            self->posValid = 1;
        }
    }
}
