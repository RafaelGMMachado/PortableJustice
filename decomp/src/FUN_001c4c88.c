/* Soma experiencia (0..100) ao heroi do ator; ao cruzar um limiar registra o premio. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { u8 pad[6]; u8 xp; u8 state; u8 value; u8 pad2[0xAF]; } Hero;
typedef struct { u8 pad[0x368]; s32 id; u8 pad2[0x5C]; u16 f3c8; u16 pad3; s32 f3cc; } Actor;
typedef struct { s8 v[5]; } Tab5;

extern Hero D_006C2D60[];
extern const Tab5 D_003F8838[];
extern const Tab5 D_003F8840[];
extern u16 D_003F8604;
asm(".extern D_003F8604, 2");

extern void FUN_001c87a0(s32, s32);

void FUN_001c4c88(Actor *self, s16 amount)
{
    Hero *hero = &D_006C2D60[self->id];

    if (amount > 0) {
        Tab5 lim = D_003F8838[0];
        Tab5 val = D_003F8840[0];
        s8 next = hero->xp + amount;
        s32 i;

        for (i = 0; i < 5; i++) {
            if ((s8)hero->xp < lim.v[i] && next >= lim.v[i]) {
                hero->state = 0x12;
                hero->value = val.v[i];
                break;
            }
        }
    }
    hero->xp += amount;
    if ((s8)hero->xp > 100)
        hero->xp = 100;
    else if ((s8)hero->xp < 0)
        hero->xp = 0;
    self->f3c8 = D_003F8604;
    if ((s8)hero->xp == 100) {
        hero->state = 0;
        self->f3cc = 1;
        FUN_001c87a0(self->id, 8);
    }
}
