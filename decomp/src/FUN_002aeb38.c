/* FUN_002aeb38: ricochete: som no primeiro toque, amortece a velocidade e as vezes solta
 * faiscas e um efeito em posicao sorteada. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Obj {
    struct VE *vt;          /* 0x00 */
    char p4[0x54];
    V3 vel;                 /* 0x58 */
    char p64[0x42];
    s8 hits;                /* 0xA6 */
    s8 soft;                /* 0xA7 */
    s8 spark;               /* 0xA8 */
    char pA9[3];
    f32 floor;              /* 0xAC */
    char pB0[8];
    s8 *marks;              /* 0xB8 */
    char pBC[0x20];
    void *sounds[3];        /* 0xDC */
} Obj;

typedef V3 *(*PosFn)(void *);

extern s32 lib_rand(void);
extern void FUN_001a43f8(void *snd, Obj *self, f32 vol);
extern void floor_sprite_add_rotated(V3 *pos, s16 rot, s32 a2, s32 a3, s32 a4, f32 size);
extern s32 FUN_0017b380(s32 id);
extern void StaticFire_construct_00149bb8(s32 snd, V3 *pos, s32 time, s32 a3, s32 a4, f32 range, f32 vol);
extern u32 D_003F7278;
extern struct { u32 v; } D_003F727C;

static inline u32 rnd(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

static inline u32 rnd16(void) {
    D_003F727C.v = D_003F727C.v * 0x19660D + 0x3C6EF35F;
    return D_003F727C.v >> 16;
}

static inline f32 rndf(void) {
    return (f32)(s32)rnd16() * (1.0f / 65536.0f);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void FUN_002aeb38(Obj *self) {
    V3 pos;
    V3 at;
    struct VE *e = &self->vt[1];
    f32 k;

    pos = *((PosFn)e->f)((char *)self + e->d);
    if (self->hits == 0) {
        FUN_001a43f8(self->sounds[lib_rand() % 3], self, 1.0f);
    }
    self->hits++;
    k = 0.5f;
    if (self->soft != 0) {
        k = 0.33f;
    }
    v3_scale(&self->vel, k);
    if (self->vel.z < 0.0f) {
        self->vel.z = -self->vel.z;
        if (self->hits != 1 && self->marks != 0 && *self->marks < 3) {
            if (!(rnd16() & 3)) {
                v3_set(&at, pos.x, pos.y, self->floor + 1.0f);
                floor_sprite_add_rotated(&at, rnd16(), 0xF, 0, 0, 48.0f);
                (*self->marks)++;
            }
        }
    }
    if (self->spark) {
        if ((s32)rnd(100) < 20) {
            at.x = pos.x + (rndf() - 0.5f) * (rndf() * 40.0f + 10.0f);
            at.y = pos.y + (rndf() - 0.5f) * (rndf() * 40.0f + 10.0f);
            at.z = self->floor;
            {
                s32 snd = FUN_0017b380(0x4B8);

                StaticFire_construct_00149bb8(snd, &at, (rnd16() % 10 + 4) * 60, 0, 0, 240.0f, 0.5f);
            }
        }
    }
}
