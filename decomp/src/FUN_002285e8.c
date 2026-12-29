/* SpellPinball: percorre a lista de alvos e diz se algum ainda esta livre (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Handle { void *p; } Handle;
typedef struct Pinball {
    char pad0[0x3C];
    s32 max;                /* 0x3C */
    s32 count;              /* 0x40 */
    s32 hits;               /* 0x44 */
    s32 cur;                /* 0x48 */
    s32 x4C;
    Handle target[16];      /* 0x50 */
} Pinball;

typedef struct Slot { char pad0[0x50]; Handle h; } Slot;
static inline s32 hval(Handle *h) { return h->p != 0; }
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);

s32 FUN_002285e8(Pinball *self)
{
    s32 wrapped;

    if (self->count == 0)
        return 0;
    wrapped = 0;
    self->cur++;
    if (self->hits < self->max && self->cur == self->count && !wrapped) {
        self->cur = 0;
        wrapped = 1;
    }
    while (self->cur < self->count) {
        if (hval(&((Slot *)((Handle *)self + self->cur))->h)) {
            if (!(actor_get_flags(handle_target(&((Slot *)((Handle *)self + self->cur))->h)) & 0x800000))
                return 1;
        }
        self->cur++;
        if (self->hits < self->max && self->cur == self->count && !wrapped) {
            self->cur = 0;
            wrapped = 1;
        }
    }
    return 0;
}
