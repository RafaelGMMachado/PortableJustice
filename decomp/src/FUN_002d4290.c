#include "../include/function_names.h"
asm(".extern D_003F9AD8, 4");
asm(".extern D_003F9AC4, 4");

typedef int s32;
typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct Self {
    char pad0[0x494];
    void *anim;
    char pad498[0x848 - 0x498];
    s32 timer;
} Self;

extern void *D_003F9AD8;
extern void *D_003F9AC4;
extern char D_003E7338[];

extern void FUN_002d3f90(Self *, s32);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void FUN_002a8560(void *, s32);
extern void FUN_002cae10(Self *, char *);
extern void *lump_get_entry(void *, void *, s32);
extern void FUN_001a43f8(void *, Self *, f32);
extern void FUN_001a4038(s32);
extern void FUN_002cdc00(Self *, s32);

/* Encerra o estado atual: limpa o bit 39 das flags, toca o som e libera o temporizador. */
void FUN_002d4290(Self *self)
{
    FUN_002d3f90(self, 0);
    FUN_00188fd0(self, actor_get_flags(self) & ~((s64)1 << 39));
    FUN_002a8560(self->anim, 2);
    FUN_002cae10(self, D_003E7338);
    FUN_001a43f8(lump_get_entry(D_003F9AD8, D_003F9AC4, 1), self, 1.0f);
    if (self->timer >= 0) {
        FUN_001a4038(self->timer);
        self->timer = -1;
    }
    FUN_002cdc00(self, 0);
}
