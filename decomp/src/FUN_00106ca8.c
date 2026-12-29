/* Recalcula o tempo de cada slot do pool (fmod do tempo global pela duração do objeto) e reagenda. */
#include "../include/function_names.h"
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

extern s32 D_003F736C;
extern f32 lib_fmodf(f32 a, f32 b);
extern void FUN_00104eb8(Slot *s);

void FUN_00106ca8(Pool *pool)
{
    s32 i;

    for (i = 0; i < pool->count; i++) {
        Slot *s = &pool->slots[i];
        s->time = lib_fmodf((f32)D_003F736C / 60.0f * 60.0f, (f32)s->key->len);
        FUN_00104eb8(s);
    }
}
