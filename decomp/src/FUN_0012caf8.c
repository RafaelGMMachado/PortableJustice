#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Q12caf8 {
    char pad[0x3E8];
    s32 f3E8;
    char pad3EC[4];
    s32 f3F0;
    char pad3F4[0xC];
    s32 f400;
} Q12caf8;

extern char D_003B43A8[];
extern Q12caf8 *handle_target(void *);
extern s64 actor_get_flags(void *);
extern void Effect_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

void EffectTeleport_destroy(char *self, s32 flags) {
    char *h = self + 4;
    *(char **)(self + 8) = D_003B43A8;
    if (actor_get_flags(handle_target(h)) & 0x100000) {
        Q12caf8 *q = handle_target(h);
        q->f400 = 0;
        q->f3F0 = 0;
        q->f3E8 = 0;
    }
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
