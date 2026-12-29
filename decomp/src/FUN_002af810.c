/* FUN_002af810: ricochete: amortece a velocidade e as vezes cria um efeito em posicao sorteada.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Obj {
    struct VE *vt;          /* 0x00 */
    char p4[0x54];
    V3 vel;                 /* 0x58 */
    u8 hits;                /* 0x64 */
    s8 spark;               /* 0x65 */
} Obj;

typedef V3 *(*PosFn)(void *);

extern s32 FUN_0017b380(s32 id);
extern void StaticFire_construct_00149bb8(s32 snd, V3 *pos, s32 time, s32 a3, s32 a4, f32 range, f32 vol);
extern u32 D_003F7278;
extern u32 D_003F727C;

static inline u32 rnd(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

static inline f32 rndf(void) {
    D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F727C >> 16) * (1.0f / 65536.0f);
}

static inline u32 rnd2(u32 n) {
    D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
    return (D_003F727C >> 16) % n;
}

static inline void v3_scale(V3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void FUN_002af810(Obj *self) {
    V3 pos;
    V3 at;
    struct VE *e = &self->vt[1];

    pos = *((PosFn)e->f)((char *)self + e->d);
    self->hits++;
    v3_scale(&self->vel, 0.5f);
    if (self->vel.z < 0.0f)
        self->vel.z = -self->vel.z;
    if (self->spark) {
        if ((s32)rnd(100) < 20) {
            at.x = pos.x + (rndf() - 0.5f) * (rndf() * 40.0f + 10.0f);
            at.y = pos.y + (rndf() - 0.5f) * (rndf() * 40.0f + 10.0f);
            at.z = pos.z;
            {
                s32 snd = FUN_0017b380(0x4B8);
                StaticFire_construct_00149bb8(snd, &at, (rnd2(3) + 2) * 60, 0, 0, 240.0f, 0.5f);
            }
        }
    }
}
