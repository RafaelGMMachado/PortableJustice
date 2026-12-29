/* SpellBlowBackBreath: emite, por sorteio, as partículas do sopro num ponto. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Mat34 { f32 m[12]; } Mat34;

/* Objeto preso ao dono (carona, corda...): só o empurrão interessa aqui. */
typedef struct Ctrl {
    char p000[0x300];
    Mat34 mat;              /* 0x300 */
    char p330[0x60];
    V3 push;                /* 0x390 */
} Ctrl;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x26];
    s32 id;                 /* 0x02C */
    char p030[0x78];
    char pool[4];           /* 0x0A8 */
    s8 fAC;                 /* 0x0AC */
    char p0AD[0x1B3];
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 x3DC;               /* 0x3DC */
    char p3E0[0xBC];
    Ctrl *ctrl;             /* 0x49C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Sheet;

typedef struct Breath {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    Actor *actor;           /* 0x30 */
    V3 org;                 /* 0x34 */
    f32 len;                /* 0x40 */
    f32 reach;              /* 0x44 */
    V3 axis;                /* 0x48 */
    V3 side;                /* 0x54 */
    V3 side2;               /* 0x60 */
    V3 up;                  /* 0x6C */
    s32 tStart;             /* 0x78 */
    s32 tAnim;              /* 0x7C */
    s32 tEnd;               /* 0x80 */
    s32 snd;                /* 0x84 */
} Breath;

extern char D_006C45F8[], D_006C4650[], D_006C46A8[], D_006C4700[], D_006C4758[];

extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_001f9490(Breath *, V3 *, V3 *);
extern f32 sqrtf(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* sorteio de 0 a 1 com a semente do próprio poder */
static inline f32 frand(Breath *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

void FUN_001f9728(Breath *self, V3 *pos, V3 *vel)
{
    if (frand(self) < 0.575001f) {
        particle_add(D_006C45F8, pos, vel, 0.0f);
        FUN_001f9490(self, pos, vel);
    }
    if (frand(self) < 0.05f) {
        particle_add(D_006C4650, pos, vel, 0.0f);
        FUN_001f9490(self, pos, vel);
    }
    if (frand(self) < 0.015f) {
        V3 d;

        v3_sub(&d, &self->org, pos);
        if (sqrtf(v3_dot(&d, &d)) > 50.0f) {
            particle_add(D_006C4700, pos, vel, 0.0f);
            FUN_001f9490(self, pos, vel);
        }
    }
    if (frand(self) < 0.02f) {
        particle_add(D_006C46A8, pos, vel, 0.0f);
        FUN_001f9490(self, pos, vel);
    }
    if (frand(self) < 0.0f) {
        particle_add(D_006C4758, pos, vel, 0.0f);
        FUN_001f9490(self, pos, vel);
    }
}
