#include "../include/function_names.h"
typedef int s32;
struct VEnt { short delta; short index; void (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; s32 flags; };
extern char *handle_target(void *);
static inline s32 dif(s32 a, s32 k) { return a ^ k; }

s32 EffectGlanternFly_v2(struct Obj *self)
{
    char *m = handle_target((char *)self + 4);
    if (self->flags & 1) {
        s32 x;
        if (*(s32 *)(m + 0x3DC)) return 1;
        x = 0;
        if (dif(*(s32 *)(m + 0x784), 8) && dif(*(s32 *)(m + 0x78C), 8) && dif(*(s32 *)(m + 0x788), 8)
            && (dif(*(s32 *)(m + 0x784), 6) || dif(*(s32 *)(m + 0x5BC), 2)))
            x = 1;
        if (!x) return 1;
    }
    if (self) {
        if (self->vt) { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 0; }
        else { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 0; }
    }
    return 0;
}
