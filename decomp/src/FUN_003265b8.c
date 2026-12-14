/* Nativa AMX: aplica uma função de libm a um float; erro 26 se o resultado for negativo (provável floatsqroot). Nomes são hipóteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s32 f0; f32 value; } Param;

extern f64 FUN_00345a88(f32 value);   /* float -> double */
extern f64 FUN_0036dc90(f64 x);
extern f32 FUN_00345798(f64 value);   /* double -> float */
extern s32 FUN_00325d08(void *amx, s32 error);

static inline s32 ftoc(f32 value)
{
    union { f32 v; s32 i; } r;
    r.v = value;
    return r.i;
}

s32 FUN_003265b8(void *amx, Param *p)
{
    f32 value = FUN_00345798(FUN_0036dc90(FUN_00345a88(p->value)));

    if (value < 0.0f)
        return FUN_00325d08(amx, 26);
    return ftoc(value);
}
