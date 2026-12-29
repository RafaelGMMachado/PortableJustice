#include "../include/function_names.h"
#include "../include/common.h"

static inline s32 join_bits(s32 a, s32 b)
{
    return a | b;
}

typedef struct {
    s32 f00;
    char pool[4];
    s8 n;
    s8 max;
} Self;

extern const char D_003E5FB0[];
extern void debug_print(s32, const char *);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_00106b78(void *, void *, s32);
extern void FUN_001068b8(void *, void *, s32, f32, f32, f32, f32, f32);
extern void FUN_00106dc0(void *);

void StandardAnimation_v3(Self *self, u16 anim, void *key, u16 flags)
{
    s32 mode;
    s32 n;

    n = self->n;
    asm("");
    if (n >= self->max) {
        debug_print(0x1000, D_003E5FB0);
        return;
    }
#ifdef __mips__
    asm("" : "=r"(mode) : "0"(0x800));
#else
    mode = 0x800;
#endif
    if (flags & 1)
        mode = 0x801;
    mode = join_bits(flags & 2, mode);
    if (flags & 0x20)
        { mode &= ~1u; mode |= 4; }
    if (flags & 0x40)
        mode &= ~0x800u;

    if ((flags & 0x18) == 0x18) {
        FUN_00106938(self->pool, key, mode | anim, 0.1f, 0.1f);
    } else if (flags & 8) {
        FUN_00106a88(0.1f, self->pool, key, mode | anim);
    } else if ((flags & 0x300) == 0x300) {
        FUN_00106938(self->pool, key, mode | anim, 0.5f, 0.5f);
    } else if (flags & 0x100) {
        FUN_00106a88(0.5f, self->pool, key, mode | anim);
    } else if (flags & 4) {
        FUN_00106b78(self->pool, key, mode | anim);
    } else {
        FUN_001068b8(self->pool, key, mode | anim, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    }
    if (flags & 0x80)
        FUN_00106dc0(self->pool);
}
