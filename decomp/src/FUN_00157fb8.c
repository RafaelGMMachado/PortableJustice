/* FUN_00157fb8: solta "count" particulas em quadros sorteados da animacao, com velocidade
 * no angulo dado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Rng { u32 seed; };

extern struct Rng D_003F7278;
extern struct Rng D_003F727C;

extern s32 FUN_00180d48(void *anim);
extern void FUN_00180f88(void *anim, void *model, V3 *pos, s32 angle, s32 frame, V3 *out, f32 *outY,
                         void *mtx, f32 scale);
extern f32 FUN_00142c98(s32 angle);
extern f32 FUN_00142d50(s32 angle);
extern void *FUN_0017b380(s32 size);
extern void LooseRockChunk_construct(void *mem, V3 *vel, s32 type);

static inline u32 rnd(struct Rng *r) {
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

void FUN_00157fb8(void *anim, void *model, BYREF_PARAM(V3, pos), s16 angle, f32 scale, f32 speed, s32 unused,
                  s32 count) { BYREF_LOCAL(V3, pos)
    V3 *pp = &pos;
    V3 vel;
    f32 outY;
    s32 n;
    s32 r;

    n = FUN_00180d48(anim);
    if (n > 0) {
        while (count > 0) {
            s32 frame = (s32)rnd(&D_003F7278) % n;
            s32 type;

            v3set(&vel, 0.0f, 0.0f, 0.0f);
            FUN_00180f88(anim, model, pp, angle, frame, &vel, &outY, 0, scale);

            {
                u32 m = rnd(&D_003F727C) % (u32)10;

                r = (u16)m;
                asm("" : : "r"(m));
            }
            if (r == 0)
                type = 2;
            else if (r < 3)
                type = 3;
            else {
                asm("");
                type = 4;
            }

            if (speed != 0.0f) {
                V3 d;

                v3set(&d, FUN_00142c98(angle) * speed, FUN_00142d50(angle) * speed, 0.0f);
                v3set(&vel, vel.x + d.x, vel.y + d.y, vel.z + d.z);
            }
            count--;
            LooseRockChunk_construct(FUN_0017b380(0x248), &vel, type);
        }
    }
}
