/* FUN_00269938: atualiza o clima: chuva em volta da câmera (duas camadas), rajadas de vento e relâmpagos.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Emit { s32 w[22]; } Emit;

/* Parâmetros de sprite passados à FUN_0018b530. */
typedef struct Look {       /* 0x14 */
    u8 a[8];                /* 0x00 */
    s16 from, to, len;      /* 0x08 */
    u8 b0, b1, b2;          /* 0x0E */
} Look;

/* Relâmpago: direção, cores e duração. */
typedef struct Flash {      /* 0x38 */
    V3 v;                   /* 0x00 */
    char pC[0x20];
    u8 c0[4];               /* 0x2C */
    u8 c1[4];               /* 0x30 */
    s32 life;               /* 0x34 */
} Flash;

typedef struct Weather {
    char p000[0xB8];
    Flash flash;            /* 0x0B8 */
    s32 flashOn;            /* 0x0F0 */
    s32 flashAt;            /* 0x0F4 */
    Look look1;             /* 0x0F8 */
    char p10A[0x140 - 0x10A];
    Emit em1;               /* 0x140 */
    s32 n1;                 /* 0x198 */
    s32 speed1, dspeed1;    /* 0x19C */
    s32 yaw1, dyaw1;        /* 0x1A4 */
    s32 pitch1, dpitch1;    /* 0x1AC */
    s32 wind1;              /* 0x1B4 */
    Look look2;             /* 0x1B8 */
    char p1CA[0x200 - 0x1CA];
    Emit em2;               /* 0x200 */
    s32 n2;                 /* 0x258 */
    s32 speed2, dspeed2;    /* 0x25C */
    s32 yaw2, dyaw2;        /* 0x264 */
    s32 pitch2, dpitch2;    /* 0x26C */
    s32 wind2;              /* 0x274 */
    s32 gustOn, gustOff;    /* 0x278 */
    s32 windYaw;            /* 0x280 */
    s32 gustAt;             /* 0x284 */
    s32 f288;               /* 0x288 */
    s32 flashGap, flashLen; /* 0x28C */
    s32 flashYaw;           /* 0x294 */
    s32 dc[8];              /* 0x298 */
    s32 dlife;              /* 0x2B8 */
    s32 on;                 /* 0x2BC */
} Weather;

typedef struct Mat33 { f32 m[3][3]; } Mat33;

extern Mat33 D_006BC800;
extern V3 D_006BC8F0;
extern struct { s32 v; } D_003F7EA8;
extern s32 D_003F7368;
extern s32 D_003F736C;
extern struct { s32 v; } D_003F9460;
#define G9460 D_003F9460.v
extern s16 D_003F945C;
extern s32 D_003FAA60;
asm(".extern D_003F9460, 4");
asm(".extern D_003F945C, 2");

extern f32 sqrtf(f32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_001b5000(s32, V3 *);
extern void FUN_0018b530(Emit *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void particle_add(Emit *, V3 *, V3 *, f32);
extern void FUN_00172a08(Flash *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_norm(V3 *v)
{
    v3_scale(v, 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z));
}
static inline f32 around(Weather *w, f32 c) { return FUN_00188c88(w) + c; }

#define GUST(n) { f32 r = FUN_00188c88(self); self->gustAt = D_003F736C + n + (s32)((r + -0.5f) * n); }

#define pos u.v.p
#define dir u.v.d
#define f u.fl

void Weather_v23(Weather *self)
{
    V3 eye = D_006BC8F0;
    V3 fwd;
    union {
        struct { V3 p; s32 pad; V3 d; } v;
        Flash fl;
    } u;                    /* as vagas dos laços são reaproveitadas pelo relâmpago */
    V3 t;
    s32 pad[8];
    s32 i;

    v3_set(&fwd, D_006BC800.m[0][2], D_006BC800.m[1][2], D_006BC800.m[2][2]);
    v3_norm(&fwd);
    v3_scale(&fwd, 400.0f);
    v3_add(&eye, &fwd);
    asm("");
    if (self->on) {
    D_003F7EA8.v = 0;

    {
    for (i = 0; i < self->n1; i++) {
        s16 yaw, pitch;
        f32 zero;

        {
            f32 x = around(self, -0.5f) * 2.0f;
            f32 y = around(self, -0.5f) * 2.0f;
            v3_set(&pos, x * 350.0f, y * 350.0f, 0.0f); zero = 0.0f;
        }
        pos.z = 200.0f;
        pos.z += (f32)(s32)(FUN_00188c60(self) % 200) + -100.0f;
        yaw = self->yaw1 + (s32)((FUN_00188c88(self) - 0.5f) * self->dyaw1);
        pitch = self->pitch1 + (s32)((FUN_00188c88(self) - 0.5f) * self->dpitch1);
        v3_set(&dir, zero, zero, zero);
        dir.x = FUN_00142c98(yaw) * FUN_00142c98(pitch);
        dir.y = FUN_00142d50(yaw) * FUN_00142c98(pitch);
        dir.z = FUN_00142d50(pitch);
        v3_scale(&dir, self->speed1 + (FUN_00188c88(self) - 0.5f) * self->dspeed1);
        dir.x += FUN_00142c98(self->windYaw) * self->wind1;
        dir.y += FUN_00142d50(self->windYaw) * self->wind1;
        v3_set(&pos, pos.x + eye.x, pos.y + eye.y, pos.z + eye.z);
        FUN_0018b530(&self->em1, self->look1.a[0], self->look1.a[1], self->look1.a[2], self->look1.a[3],
                     self->look1.a[4], self->look1.a[5], self->look1.a[6], self->look1.from, self->look1.to,
                     self->look1.len, self->look1.a[7], self->look1.b0, self->look1.b1, self->look1.b2, 0);
        particle_add(&self->em1, &pos, &dir, zero);
    }

    }
    {
    for (i = 0; i < self->n2; i++) {
        s16 yaw, pitch;
        f32 zero;

        {
            f32 x = around(self, -0.5f) * 2.0f;
            f32 y = around(self, -0.5f) * 2.0f;
            v3_set(&pos, x * 500.0f, y * 500.0f, 0.0f); zero = 0.0f;
        }
        yaw = self->yaw2 + (s32)((FUN_00188c88(self) - 0.5f) * self->dyaw2);
        pitch = self->pitch2 + (s32)((FUN_00188c88(self) - 0.5f) * self->dpitch2);
        v3_set(&dir, zero, zero, zero);
        dir.x = FUN_00142c98(yaw) * FUN_00142c98(pitch);
        dir.y = FUN_00142d50(yaw) * FUN_00142c98(pitch);
        dir.z = FUN_00142d50(pitch);
        v3_scale(&dir, self->speed2 + (FUN_00188c88(self) - 0.5f) * self->dspeed2);
        dir.x += FUN_00142c98(self->windYaw) * self->wind2;
        dir.y += FUN_00142d50(self->windYaw) * self->wind2;
        v3_set(&pos, pos.x + eye.x, pos.y + eye.y, pos.z + eye.z);
        pos.z = FUN_001b5000(D_003F7368, &pos) + 5.0f;
        FUN_0018b530(&self->em2, self->look2.a[0], self->look2.a[1], self->look2.a[2], self->look2.a[3],
                     self->look2.a[4], self->look2.a[5], self->look2.a[6], self->look2.from, self->look2.to,
                     self->look2.len, self->look2.a[7], self->look2.b0, self->look2.b1, self->look2.b2, 0);
        particle_add(&self->em2, &pos, &dir, zero);
    }

    }
    if (self->gustAt < D_003F736C) {
        if (G9460 && self->gustOff) {
            G9460 = 0;
            GUST(self->gustOff);
        } else if (self->gustOn) {
            G9460 = 1;
            D_003F945C = self->windYaw;
            GUST(self->gustOn);
        }
    }
    if (self->f288)
        D_003FAA60 |= 0x100;
    else
        D_003FAA60 &= ~0x100;

    if (self->flashGap) {
        if (self->flashOn) {
            if (self->flashAt < D_003F736C && self->flashLen) {
                self->flashOn = 0;
                self->flashAt = D_003F736C + self->flashLen / 2 + (s32)(FUN_00188c88(self) * self->flashLen);
            }
        } else if (self->flashAt < D_003F736C) {

            FUN_00172a08(&self->flash);
            f = self->flash;
            if (!self->flashYaw) {
                f.v = self->flash.v;
            } else {
                f32 x = FUN_00142c98(self->flashYaw);
                f32 y = FUN_00142d50(self->flashYaw);
                v3_set(&t, x, y, 0.0f);
                f.v = t;
            }
            f.c0[0] += self->dc[0];
            f.c0[1] += self->dc[1];
            f.c0[2] += self->dc[2];
            f.c0[3] += self->dc[3];
            f.c1[0] += self->dc[4];
            f.c1[1] += self->dc[5];
            f.c1[2] += self->dc[6];
            f.c1[3] += self->dc[7];
            f.life += self->dlife;
            self->flashOn = 1;
            self->flashAt = D_003F736C + self->flashGap / 2 + (s32)(FUN_00188c88(self) * self->flashGap);
        }
    }
    D_003F7EA8.v = 1;
    }
}
