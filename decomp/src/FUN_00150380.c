#include "../include/function_names.h"
#include "../include/common.h"

extern char D_003B5978[];
extern s32 D_003F736C;
#ifdef __mips__
asm(".extern D_003F736C, 4");
#endif
extern void GameObject_construct_00188550(void *, s32, void *, s32);
extern void FUN_00173128(void *);
extern void handle_set(void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00181ce8(void *);

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct Sub {
    s32 w0;
    s32 w4;
    s8 b8;
    s8 b9;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h20;
    s16 h22;
    s16 h24;
    f32 f28;
    f32 f32_;
    f32 f36;
    f32 f40;
    f32 f44;
} Sub;

static inline V3 *v3zero(V3 *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
    return v;
}

void *LightEffect_construct(char *self, V3 *a1, s32 a2, s32 a3,
                   f32 f12, f32 f13, f32 f14, f32 f15,
                   f32 f16, f32 f17, f32 f18, f32 f19,
                   f32 f208, f32 f216, f32 f224, f32 f232)
{
    V3 tmp;
    V3 tmp2;
    Sub *sub;
    f32 k;
    f32 scale;
    s16 hA;
    s16 hB;
    s16 hC;
    s16 hD;
    s32 n;
    s32 m;

    tmp = *a1;
    GameObject_construct_00188550(self, 0, &tmp, 0);
    *(void **)self = D_003B5978;
    k = 1.0f / (f208 * f208);
    sub = (Sub *)(self + 88);
    tmp2 = tmp;
    hB = (s16)(s32)f12;
    v3zero((V3 *)(self + 136));
    sub->b9 = 0;
    hC = (s16)(s32)f13;
    hD = (s16)(s32)f14;
    *(V3 *)(self + 136) = tmp2;
    sub->f32_ = k;
    hA = (s16)(s32)f15;
    sub->h16 = hA;
    sub->h24 = hA;
    sub->f28 = f208;
    sub->h10 = hB;
    sub->f40 = k;
    sub->f36 = f208;
    sub->h12 = hC;
    sub->h14 = hD;
    sub->h18 = hB;
    sub->h20 = hC;
    sub->b8 = 0;
    sub->f44 = f224;
    sub->h22 = hD;
    sub->w0 = 0;
    sub->w4 = 0;
    FUN_00173128(sub);
    *(s32 *)(self + 148) = 0;
    handle_set(self + 148, 0);
    FUN_00188fd0(self, actor_get_flags(self) | 0x200200);
    if (a2 != 0)
        handle_set(self + 148, a2);

    m = (s32)(60.0f * f232);
    n = m > 0 ? m : 1;
    scale = 1.0f / (f32)n;
    if (0.0f < f232) {
        *(s32 *)(self + 192) = D_003F736C + n;
    } else {
        scale = 1e-5f;
        *(s32 *)(self + 192) = -1;
    }
    *(f32 *)(self + 152) = f12;
    *(f32 *)(self + 184) = f208;
    *(f32 *)(self + 168) = (f16 - f12) * scale;
    *(f32 *)(self + 156) = f13;
    *(f32 *)(self + 160) = f14;
    *(f32 *)(self + 172) = (f17 - f13) * scale;
    *(f32 *)(self + 164) = f15;
    *(f32 *)(self + 176) = (f18 - f14) * scale;
    *(f32 *)(self + 180) = (f19 - f15) * scale;
    *(f32 *)(self + 188) = (f216 - f208) * scale;
    FUN_00181ce8(self);
    *(s32 *)(self + 196) = a3;
    return self;
}
