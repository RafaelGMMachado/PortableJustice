#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0xA8];
    char pool[4];
} Model;

typedef struct {
    s32 f00;
    Model *model;
} Self;

extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_00106b78(void *, void *, s32);
extern void FUN_001068b8(void *, void *, s32, f32, f32, f32, f32, f32);

static inline s32 join_bits(s32 a, s32 b)
{
    return a | b;
}

static inline s32 pick(s32 f)
{
    s32 r = 3;
    if (!(f & 1))
        r = 0;
    return r;
}

void CreatureAnimation_v3(Self *self, u16 anim, void *key, s32 arg3)
{
    u16 flags = arg3;
    s32 mode = pick(flags);

    arg3 = flags & 2;
    mode = join_bits(arg3, mode);

    if ((flags & 0x18) == 0x18) {
        FUN_00106938(self->model->pool, key, mode | (anim | 0x800), 0.1f, 0.1f);
    } else if (flags & 8) {
        FUN_00106a88(0.1f, self->model->pool, key, mode | (anim | 0x800));
    } else if ((flags & 0x300) == 0x300) {
        FUN_00106938(self->model->pool, key, mode | (anim | 0x800), 0.5f, 0.5f);
    } else if (flags & 0x100) {
        FUN_00106a88(0.5f, self->model->pool, key, mode | (anim | 0x800));
    } else if (flags & 4) {
        FUN_00106b78(self->model->pool, key, mode | (anim | 0x800));
    } else {
        FUN_001068b8(self->model->pool, key, mode | (anim | 0x800), 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    }
}
