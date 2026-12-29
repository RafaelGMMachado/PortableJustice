#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9880, 4");

typedef struct V3 { f32 x, y, z; } V3;
struct Seed { u32 s; };

extern struct Seed D_003F7278;
extern char D_003F9878[];
extern char *D_003F9880;
extern char *D_003F9884;
extern char D_006CA4F0[];

extern void FUN_001552e0(V3 *, f32, s32, s32, void *, V3 *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline char *pick(s32 c, char *a, char *b)
{
    return c ? a : b;
}

void FUN_00297a88(V3 *pos, f32 speed)
{
    V3 dir;
    V3 p;
    void *snd;

    v3_set(&dir, 0.0f, 0.0f, 3.0f);
    p = *pos;
    FUN_001552e0(&p, speed, 20, 20, D_006CA4F0, &dir);
    { char *a = D_003F9880; snd = lump_get_entry(D_003F9878, pick((s32)(rnd() % 100) < 50, a, D_003F9884), 1); }
    p = *pos;
    FUN_001a4640(snd, &p, 1.0f);
}
