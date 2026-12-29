/* dirty::ParticleEffectQueue: destrutor. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F7AE0, 4");
asm(".extern D_003F9854, 4");
#include "../include/common.h"

typedef struct Sound {
    char pad[0x52C];
    s32 id;
} Sound;

typedef struct Queue {
    const void *vt;         /* 0x000 */
    char pad4[0x60];
    void *free_[100];       /* 0x064 */
    void *active[60];       /* 0x1F4 */
    void *extra[10];        /* 0x2E4 */
    Sound *sound;           /* 0x30C */
} Queue;

extern char D_003BE988[];
extern void *D_003F7AE0;
extern Queue *D_003F9854;
extern void FUN_0017c7e8(void *);
extern void FUN_00392cc8(void *, s32);
extern void FUN_00170c10(void *, s32);
extern void FUN_00181ef8(Queue *);
extern void GameObject_destroy(Queue *, s32);
extern void FUN_0017b3b0(void *);

void dirty_ParticleEffectQueue_destroy(Queue *self, s32 flags)
{
    self->vt = D_003BE988;
    {
        s32 i;

        for (i = 0; i < 100; i++) {
            if (self->free_[i])
                FUN_0017c7e8(self->free_[i]);
            self->free_[i] = 0;
        }
    }
    {
        s32 i;

        for (i = 0; i < 60; i++) {
            if (self->active[i])
                FUN_00392cc8(self->active[i], 3);
            self->active[i] = 0;
        }
    }
    {
        s32 i;

        for (i = 0; i < 10; i++) {
            if (self->extra[i])
                FUN_0017c7e8(self->extra[i]);
            self->extra[i] = 0;
        }
    }
    if (self->sound) {
        FUN_00170c10(D_003F7AE0, self->sound->id);
        self->sound = 0;
    }
    D_003F9854 = 0;
    FUN_00181ef8(self);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
