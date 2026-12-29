#include "../include/function_names.h"
#include "../include/common.h"

struct VE { s16 d; s16 pad; void *f; };
#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef void (*PFVF)(void *, f32);


extern void *handle_target(void *);

static inline void *get_child(void *o) {
    struct VE *e = VENT(o, 0x150);
    return ((PFP)e->f)((char *)o + e->d);
}

static inline void set_scale(void *o, f32 v) {
    struct VE *e = VENT(o, 0x70);
    ((PFVF)e->f)((char *)o + e->d, v);
}

typedef struct { void *p; } Handle;

typedef struct {
    /* 0x00 */ char pad0[0x38];
    /* 0x38 */ s32 snd;
    /* 0x3C */ char pad3C[0x1C];
    /* 0x58 */ Handle h[32];
} Self;

extern void FUN_001a4038(s32);

void FUN_001f28e0(Self *self) {
    s32 i;

    FUN_001a4038(self->snd);
    for (i = 0; i < 32; i++) {
        Handle *h = &self->h[i];

        if (h->p != 0) {
            set_scale(get_child(handle_target(h)), 1.0f);
        }
    }
}
