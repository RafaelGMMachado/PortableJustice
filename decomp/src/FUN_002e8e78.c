/* Passo do ataque corpo a corpo conforme o quadro da animacao e a distancia. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Actor {
    char pad[0x3DC];
    s32 f3DC;
} Actor;
typedef struct Self {
    char pad[0x48C];
    s32 pending;    /* 0x48C */
    char pad490[4];
    s32 f494;
    char pad498[0x24];
    s32 frame;      /* 0x4BC */
} Self;

extern f32 D_003FBCC4;
extern char D_003E83E0[];
extern char D_003E8468[];

extern f32 FUN_002ca258(Self *self);
extern void FUN_002e8960(Self *self);
extern void FUN_002ca790(Self *self, s32 a, s32 b);
extern void FUN_002cb580(Self *self, f32 v);
extern Actor *FUN_002ca6c8(Self *self);
extern s64 actor_get_flags(Actor *a);
extern void FUN_002cae10(Self *self, char *name);
extern s32 FUN_002cb490(Self *self);
extern void FUN_002e77e0(Self *self);

void FUN_002e8e78(Self *self) {
    f32 d = FUN_002ca258(self);

    if (self->frame == 100) {
        if (d <= D_003FBCC4) {
            self->f494 = 0;
            FUN_002e8960(self);
        } else {
            FUN_002ca790(self, 3, 0);
            FUN_002cb580(self, 4000.0f);
            self->pending = 1;
        }
    } else if (self->frame == 200 && self->pending != 0) {
        FUN_002cae10(self, D_003E83E0);
        self->pending = 0;
        self->f494 = 0;
    } else if (d <= 72.0f && self->pending != 0) {
        Actor *a = FUN_002ca6c8(self);

        if (actor_get_flags(a) & ((s64)0x8000 << 20)) {
            if (a->f3DC != 0) {
                FUN_002cae10(self, D_003E83E0);
            } else {
                FUN_002cae10(self, D_003E8468);
            }
        }
        self->pending = 0;
        self->f494 = 0;
    } else if (FUN_002cb490(self) && self->pending == 0) {
        FUN_002e77e0(self);
    }
}
