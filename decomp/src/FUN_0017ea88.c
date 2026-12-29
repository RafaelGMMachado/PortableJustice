typedef float f32;
typedef int s32;

asm(".extern D_003F7D3C, 4");
asm(".extern D_003F7D40, 4");
asm(".extern D_003F7D44, 4");
asm(".extern D_003F7D48, 4");
extern f32 D_003F7D3C;
extern f32 D_003F7D40;
extern f32 D_003F7D44;
extern s32 D_003F7D48;

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

void FUN_0017ea88(f32 x)
{
    f32 v;

    D_003F7D48 = 0;
    v = fmax_s(1.0f, x / 36.0f);
    D_003F7D3C = v;
    D_003F7D44 = v * 42.0f;
    D_003F7D40 = 1.0f / v;
}
