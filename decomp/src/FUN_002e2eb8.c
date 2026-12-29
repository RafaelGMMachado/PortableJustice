/* A cada 2 quadros emite particulas nos 2 pontos nomeados do objeto (hipotese: ossos). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Emitter Emitter;
typedef struct Names { const char *name[2]; } Names;
typedef struct Self { char pad[0x498]; s32 f498; } Self;

extern s32 D_003F736C;
extern Names D_003F9B60[];
extern Emitter D_006CC110;

extern void FUN_002cb8b0(Self *self);
extern s32 FUN_002cb490(Self *self);
extern void FUN_002e2d68(Self *self);
extern void FUN_00259790(Self *self, const char *name, V3 *pos, V3 *dir);
extern void particle_add(Emitter *e, V3 *pos, V3 *dir, f32 t);

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_scale(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline s32 frame_mod(s32 n) {
    return D_003F736C % n;
}

void FUN_002e2eb8(Self *self) {
    FUN_002cb8b0(self);
    if (frame_mod(2) == 0) {
        Names names = D_003F9B60[0];
        s32 i;

        for (i = 0; i < 2; i++) {
            if (self->f498 == 0) {
                if (i == 0) {
                    continue;
                }
            } else if (i == 1) {
                continue;
            }
            {
                const char *name = names.name[i];
                V3 pos, dir;
                V3 *p = &pos;
                V3 *d = &dir;

                v3_zero(&pos);
                v3_zero(&dir);
                FUN_00259790(self, name, p, d);
                v3_scale(&dir, 20.0f);
                particle_add(&D_006CC110, p, d, 0.0f);
            }
        }
    }
    if (FUN_002cb490(self)) {
        FUN_002e2d68(self);
    }
}
