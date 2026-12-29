/* PlayerStateNormal: sai do estado, zerando o combo e encerrando a ação. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Slot { f32 a, b, c, d, e; char pad[12]; } Slot;
typedef struct Hero {
    char pad0[0xB8];
    Slot slot[4];   /* 0xB8 */
    char pad138[0x244];
    f32 f37C;       /* 0x37C */
    char pad380[0x418];
    s32 state;      /* 0x798 */
    char pad79C[0x8C];
    f32 f828;       /* 0x828 */
} Hero;
typedef struct Self {
    Hero *hero;
    char pad4[0xC];
    s32 f10;        /* 0x10 */
} Self;

extern s32 FUN_001ca4f0(Hero *hero);
extern void FUN_001ca728(Hero *hero);
extern void FUN_001caf90(Hero *hero, s32 v);
extern void FUN_001ca4e8(Hero *hero, s32 v);

void PlayerStateNormal_v2(Self *self)
{
    if (FUN_001ca4f0(self->hero) == 0) {
        s32 i;

        for (i = 1; i < 4; i++) {
            self->hero->slot[i].a = self->hero->slot[i].c = 0.0f;
            self->hero->slot[i].e = 0.0f;
            self->hero->slot[i].b = self->hero->slot[i].d = 0.0f;
        }
        self->hero->f828 = 0.0f;
        self->hero->f37C = 0.0f;
    }
    if (FUN_001ca4f0(self->hero) == 2 || FUN_001ca4f0(self->hero) == 5 || self->hero->state == 2 ||
        self->hero->state == 5) {
        FUN_001ca728(self->hero);
        FUN_001caf90(self->hero, 0);
        FUN_001ca4e8(self->hero, 0);
    }
    self->f10 = 0;
}
