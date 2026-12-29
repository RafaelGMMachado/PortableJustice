#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006CA4F0[];
extern char D_003F9878[];
extern char *D_003F9870;
extern char *D_003F9874;
extern void FUN_001552e0(V3 *, f32, s32, s32, char *, V3 *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);

#ifdef __mips__
asm(".extern D_003F9870, 4");
asm(".extern D_003F9874, 16");
#endif

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

static inline char *pick(char *a)
{
    s32 r = rnd() % 100;

    return r < 50 ? a : D_003F9874;
}

void FUN_00296e58(V3 *self)
{
    V3 pos;
    V3 vel;
    V3 n;
    V3 t;
    f32 size;
    f32 up;

    size = frand() * 1.5f + 1.5f;
    up = frand() + 0.5f;
    randvec(&t);
    n = t;
    pos.x = self->x + n.x * 8.0f;
    pos.y = self->y + n.y * 8.0f;
    pos.z = self->z + n.z * 8.0f;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = up;
    FUN_001552e0(&pos, size, 10, 30, D_006CA4F0, &vel);
    {
        char *name = pick(D_003F9870);
        void *snd = lump_get_entry(D_003F9878, name, 1);

        vel = *self;
        FUN_001a4640(snd, &vel, 1.0f);
    }
}
