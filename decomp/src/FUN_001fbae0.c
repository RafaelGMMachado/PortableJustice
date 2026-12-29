/* FUN_001fbae0: SpellColdBreath, solta as particulas do sopro numa posicao: quase sempre uma nevoa (de dois
   tipos) e, em 30% das vezes, um floco; depois de cada uma sorteia a proxima (FUN_001fb450). */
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
extern char D_006C4910[];
extern char D_006C48B8[];
extern char D_006C4860[];

extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_001fb450(Emitter *, V3 *, V3 *);

static inline u32 game_rand(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

static inline f32 frand(Emitter *self) {
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

void FUN_001fbae0(Emitter *self, V3 *pos, V3 *vel) {
    if (frand(self) < 0.933f) {
        if ((s32)game_rand(100) < 50)
            particle_add(D_006C4910, pos, vel, 0.0f);
        else
            particle_add(D_006C48B8, pos, vel, 0.0f);
        FUN_001fb450(self, pos, vel);
    }
    if (frand(self) < 0.3f) {
        particle_add(D_006C4860, pos, vel, 0.0f);
        FUN_001fb450(self, pos, vel);
    }
}
