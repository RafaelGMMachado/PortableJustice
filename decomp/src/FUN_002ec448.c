#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Actor {
    char pad[0x3DC];
    s32 f3DC;
} Actor;

typedef struct { char p0[0x6C]; Actor *obj; char p70[0x48]; } Player;   /* 0xB8 por jogador */

typedef struct Self {
    char pad0[0x4E4];
    s32 f4E4;
    s32 f4E8;
    char pad4EC[0x18];
    s32 f504;
    char pad508[4];
    s32 f50C;
    char pad510[8];
    Actor *target;          /* 0x518 */
} Self;

extern Player D_006C2D60[];
extern void FUN_002cb4d0(Self *self);
extern f32 FUN_002ca018(void *o, u32 n);
extern s64 actor_get_flags(void *o);
extern void FUN_002f1528(Self *self, s32 n);

void FUN_002ec448(Self *self)
{
    f32 d0;
    f32 d1;
    f32 dp;

    FUN_002cb4d0(self);
    self->f504 = 1;
    self->f50C = -1;
    d0 = FUN_002ca018(self, 0);
    d1 = FUN_002ca018(self, 1);
    dp = FUN_002ca018(D_006C2D60[0].obj, 1);
    if (d0 < d1 && !(actor_get_flags(D_006C2D60[0].obj) & 0x800000) && !D_006C2D60[0].obj->f3DC) {
        self->target = D_006C2D60[0].obj;
        if (dp < 100.0f)
            self->f4E8 = 0x30;
    } else if (d1 < d0 && !(actor_get_flags(D_006C2D60[1].obj) & 0x800000) && !D_006C2D60[1].obj->f3DC) {
        self->target = D_006C2D60[1].obj;
        if (dp < 100.0f)
            self->f4E4 = 0x30;
    } else {
        self->target = 0;
        FUN_002cb4d0(self);
        FUN_002f1528(self, 0);
    }
}
