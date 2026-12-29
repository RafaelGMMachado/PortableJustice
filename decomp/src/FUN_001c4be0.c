/* FUN_001c4be0 (casou 41/41): aplica o ganho (proporcional a D_003F860C) ao jogador e o complemento ao outro. */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;

typedef struct {
    char pad0[0x1C];
    f32 rate;             /* 0x1C */
    char pad20[0x6C - 0x20];
    void *handle;         /* 0x6C */
    char pad70[0xB8 - 0x70];
} Player;

asm(".extern D_003F860C, 4");
extern f32 D_003F860C;
extern Player D_006C2D60[];
extern void hero_add_experience(void *handle, f32 amount);

void FUN_001c4be0(s32 side, s32 value) {
    Player *p = &D_006C2D60[side];
    Player *other = &D_006C2D60[side ^ 1];

    if (p->handle) {
        hero_add_experience(p->handle, D_003F860C * p->rate * (f32)value);
    }
    if (other) {
        hero_add_experience(other->handle, (1.0f - D_003F860C) * other->rate * (f32)value);
    }
}
