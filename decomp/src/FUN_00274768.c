#include "../include/common.h"

struct VE { s16 d; s16 pad; void *f; };
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef struct { f32 x, y, z; } V3;
typedef V3 *(*PFGET)(void *);
typedef void (*PFSET)(void *, s32, V3 *);

typedef struct {
    /* 0x00 */ s32 f0;
    /* 0x04 */ s32 f4;
    /* 0x08 */ s32 f8;
    /* 0x0C */ void *obj;
} Link;

typedef struct {
    /* 0x000 */ void *vtbl;
    /* 0x004 */ char pad4[0x1B0];
    /* 0x1B4 */ Link *link;
} Self;

static inline V3 get_pos(void *o) {
    struct VE *e = VENT(o, 8);
    return *((PFGET)e->f)((char *)o + e->d);
}

s32 FUN_00274768(Self *self) {
    if (self->link != 0) {
        void *o = self->link->obj;
        struct VE *e = VENT(self, 0x180);
        char *t = (char *)self + e->d;
        V3 v = get_pos(o);

        ((PFSET)e->f)(t, 0, &v);
    }
    return 0;
}
