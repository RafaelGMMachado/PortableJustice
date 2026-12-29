/* Sorteia o tempo do último slot do pool (fração do comprimento do objeto) e reagenda. */
#include "../include/common.h"

typedef struct {
    s32 id;
    s32 len;
} Key;

typedef struct {
    Key *key;
    char pad[0x14];
    f32 time;
    char pad1C[4];
} Slot;

typedef struct {
    s32 unk00;
    s8 count;
    s8 max;
    u16 flags;
    Slot slots[1];
} Pool;

extern u32 D_003F7278;
extern void FUN_00104eb8(Slot *s);

void FUN_00106d38(Pool *pool)
{
    Slot *s;
    u32 r;
    f32 t;
    s32 n = pool->count;
    s32 k;

    if (n == 0)
        return;
    r = D_003F7278 * 0x19660D + 0x3C6EF35F;
    k = n - 1;
    s = &pool->slots[k];
    t = (f32)(s32)(r >> 16) * 0.0000152587890625f * (f32)s->key->len;
    D_003F7278 = r;
    s->time = t;
    FUN_00104eb8(s);
}
