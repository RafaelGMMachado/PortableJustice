#include "../include/function_names.h"
#include "../include/common.h"

typedef struct H { void *p; } H;
typedef struct Player {
    char pad0[0x6C];
    void *obj;
    char pad70[0xB8 - 0x70];
} Player;

typedef struct Self {
    char pad0[0x504];
    H target;
} Self;

extern Player D_006C2D60[];

extern s64 actor_get_flags(void *);
extern f32 FUN_002ca018(Self *, s32);
extern void handle_set(H *, void *);
extern void *handle_target(H *);

static inline f32 dist_to(Self *self, s32 i)
{
    if (!(actor_get_flags(D_006C2D60[i].obj) & 0x800000)) {
        return FUN_002ca018(self, i);
    }
    return 99999.0f;
}

void FUN_002fb468(Self *self)
{
    f32 d0 = dist_to(self, 0);
    f32 d1 = dist_to(self, 1);
    H *h;

    if (d0 < d1) {
        handle_set(&self->target, D_006C2D60[0].obj);
    } else {
        handle_set(&self->target, D_006C2D60[1].obj);
    }
    h = &self->target;
    if (self->target.p != 0) {
        if (actor_get_flags(handle_target(h)) & 0x800000) {
            handle_set(h, 0);
        }
    }
}
