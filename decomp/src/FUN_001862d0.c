#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; V3 *(*f)(void *); };
typedef struct { struct VE *vt; u8 pad[8]; f32 height; } Actor;

extern s64 actor_get_flags(void *);

static inline V3 *pos(Actor *a)
{
    struct VE *e = &a->vt[1];
    return e->f((char *)a + e->d);
}

s32 FUN_001862d0(Actor *a, Actor *b, s32 unused, f32 *floor, s32 force)
{
    f32 top;
    s64 fa, fb;

    fb = actor_get_flags(b);
    fa = actor_get_flags(a);
    if ((fb | fa) & 0x400) {
        /* Sem codigo: mantem o v0 da 2a chamada vivo no caminho que segue, e o desvio sai beqzl. */
        asm("" : : "r"(fa));
        top = pos(a)->z;
        top += a->height;
        if (!(top < pos(b)->z + 3.0f)) {
            top = pos(b)->z + b->height;
            if (!(top < pos(a)->z - 5.0f)) {
                if (top - pos(a)->z < 5.0f || force) {
                    if (*floor < top)
                        *floor = top;
                    return 6;
                }
            }
        }
    }
    return 0;
}
