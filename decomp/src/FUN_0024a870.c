/* FUN_0024a870: SpellSGColdBreath, solta as particulas do sopro numa posicao: quase sempre uma nevoa (de dois
   tipos) e, em 30% das vezes, um floco; depois de cada uma sorteia a proxima (FUN_0024a3c0). */
#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    char pad00[0x4];
    u32 seed;           /* 0x04 */
} Emitter;

extern u32 D_003F7278;
extern char D_006C6D20[];
extern char D_006C6CC8[];
extern char D_006C6D78[];

extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_0024a3c0(Emitter *, V3 *, V3 *);

static inline u32 game_rand(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

static inline f32 frand(Emitter *self) {
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

void FUN_0024a870(Emitter *self, V3 *pos, V3 *vel) {
    if (frand(self) < 0.9f) {
        if ((s32)game_rand(100) < 50)
            particle_add(D_006C6D20, pos, vel, 0.0f);
        else
            particle_add(D_006C6CC8, pos, vel, 0.0f);
        FUN_0024a3c0(self, pos, vel);
    }
    if (frand(self) < 0.3f) {
        particle_add(D_006C6D78, pos, vel, 0.0f);
        FUN_0024a3c0(self, pos, vel);
    }
}
