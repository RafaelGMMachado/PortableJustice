#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Target {
    u8 pad[0x3DC];
    s32 busy;
} Target;
typedef struct Self {
    u8 pad0[0x494];
    s32 forced;
    u8 pad498[0x14];
    s32 previous;
    s32 state;
    s32 pending;
    s32 timer;
    s32 step;
} Self;

extern s32 D_003F9E40;
/* Informa o tamanho ao montador antes do uso: o ultimo store do contador sai por gp, como no original. */
__asm__(".extern D_003F9E40, 4");
extern char D_003EB5C8[];
extern char D_003EB5D8[];
extern char D_003EB5E8[];
extern char D_003EB5F8[];
extern void FUN_002cae10(Self *, const char *);
extern Target *FUN_002ca6c8(Self *);
extern s64 actor_get_flags(Target *);
extern void FUN_002cac98(Self *);
extern u32 FUN_00188c60(Self *);
extern void FUN_00314448(Self *);
extern void FUN_002cb3a8(Self *, s32);

void FUN_00315868(Self *self, s32 kind)
{
    s32 old;

    self->timer = 0;
    old = self->state;
    self->state = 5;
    self->previous = old;
    if (~kind != 0) {
        self->pending = kind;
        self->step = kind;
        if (kind == 0) {
            FUN_002cae10(self, D_003EB5C8);
        } else if (kind == 1) {
            FUN_002cae10(self, D_003EB5D8);
        } else if (kind == 2) {
            FUN_002cae10(self, D_003EB5E8);
        } else if (kind == 3) {
            FUN_00314448(self);
        }
    } else {
        Target *t = FUN_002ca6c8(self);
        s32 next;

        if ((actor_get_flags(t) & ((s64)0x8000 << 20)) && t->busy != 0) {
            self->pending = 5;
            FUN_002cae10(self, D_003EB5F8);
            FUN_002cac98(self);
            return;
        }
        next = FUN_00188c60(self) % 3;
        next = (self->step + next + 1) % 4;
        if (self->forced != 0) {
            next = 1;
        }
        if (next == 3) {
            if (D_003F9E40 < 5) {
                next = 0;
            } else {
                D_003F9E40 = 0;
            }
        } else {
            D_003F9E40++;
        }
        self->step = next;
        self->pending = next;
        if (next == 3) {
            FUN_00314448(self);
        } else {
            FUN_002cb3a8(self, next);
        }
    }
}
