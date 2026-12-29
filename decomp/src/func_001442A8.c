#include "../include/common.h"

static inline u32 rgb(f32 r, f32 g, f32 b)
{
    return (s32)(r * 255.0f) | ((s32)(g * 255.0f) << 8) | ((s32)(b * 255.0f) << 16) | 0xFF000000;
}

/* Converte HSV (cada um em [0, 1]) para cor 0xFFBBGGRR. */
u32 func_001442A8(f32 h, f32 s, f32 v)
{
    f32 f, p, q, t;
    s32 i;

    if (h < 0.0f)
        h = 0.0f;
    if (h > 1.0f)
        h = 1.0f;
    if (s < 0.0f)
        s = 0.0f;
    if (s > 1.0f)
        s = 1.0f;
    if (v < 0.0f)
        v = 0.0f;
    if (v > 1.0f)
        v = 1.0f;
    if (s == 0.0f)
        return rgb(v, v, v);
    h *= 6.0f;
    i = (s32)h;
    f = h - i;
    p = v * (1.0f - s);
    q = v * (1.0f - s * f);
    t = v * (1.0f - s * (1.0f - f));
    switch (i) {
    case 0:
        return rgb(v, t, p);
    case 1:
        return rgb(q, v, p);
    case 2:
        return rgb(p, v, t);
    case 3:
        return rgb(p, q, v);
    case 4:
        return rgb(t, p, v);
    case 5:
        return rgb(v, p, q);
    }
    return 0xFF000000;
}
