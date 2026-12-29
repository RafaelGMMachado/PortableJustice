#include "../include/function_names.h"
#include "../include/common.h"

struct VE { s16 d; s16 pad; void *f; };
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct {
    /* 0x00 */ s32 f0;
    /* 0x04 */ s32 handle;
    /* 0x08 */ void *vt;
} Self;

extern char D_003B21B0[];
extern void *handle_target(void *);
extern void Effect_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

static inline void *get_child(void *o) {
    struct VE *e = VENT(o, 0x150);
    return ((PFP)e->f)((char *)o + e->d);
}

static inline void set_scale(void *o, f32 v) {
    struct VE *e = VENT(o, 0x70);
    ((PFVF)e->f)((char *)o + e->d, v);
}

void EffectIceCube_destroy(Self *self, s32 flags) {
    self->vt = D_003B21B0;
    set_scale(get_child(handle_target(&self->handle)), 1.0f);
    Effect_destroy(self, 0);
    if (flags & 1) {
        FUN_0017b3b0(self);
    }
}
