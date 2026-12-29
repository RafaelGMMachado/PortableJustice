/* FUN_002fe718: grava o estado (id e um float da parte) num buffer e devolve os bytes escritos. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 delta; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Obj { VE *vt; u8 p4[0xE4]; s32 id; } Obj;

static inline Any *part(Obj *o) {
    VE *e = &o->vt[41];
    return e->fn((char *)o + e->delta);
}

static inline f32 value(Any *o) {
    VE *e = &o->vt[11];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

s32 boss_TheKeyPortal_v28(Obj *self, u8 *buf) {
    u8 *p;
    u8 *start;

#ifdef __mips__
    asm("" : "=r"(p) : "0"(buf));
#else
    p = buf;
#endif
    start = p;

    *(s32 *)p = self->id;
    p += 4;
    *(f32 *)p = value(part(self));
    p += 4;
    return p - start;
}
