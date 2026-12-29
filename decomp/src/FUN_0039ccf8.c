/* FUN_0039ccf8: construtor de efeito (base FUN_0011b358): dois handles, instante inicial e instante final (duracao em segundos a 60 fps). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 id;
} Handle;

typedef struct {
    char pad0[8];
    void *vtbl; /* 0x08 */
    s32 start;  /* 0x0C */
    s32 end;    /* 0x10 */
    s32 f14;    /* 0x14 */
    Handle h1;  /* 0x18 */
    Handle h2;  /* 0x1C */
} Obj;

extern void Effect_construct(Obj *self, void *name);
extern void handle_set(Handle *h, void *src);
extern char D_003C6198[];
extern struct {
    s32 ticks;
} D_003F736C;

static inline void handle_init(Handle *h, void *src) {
    h->id = 0;
    handle_set(h, src);
}

Obj *boss_EffectPersistantLightningBolt_construct(Obj *self, void *first, void *second, f32 seconds) {
    Effect_construct(self, second);
    self->vtbl = D_003C6198;
    self->f14 = 1;
    handle_init(&self->h1, first);
    handle_init(&self->h2, second);
    self->start = D_003F736C.ticks;
    self->end = D_003F736C.ticks + (s32)(seconds * 60.0f);
    return self;
}
