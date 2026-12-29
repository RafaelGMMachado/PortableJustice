typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
float FUN_00188c88(void *a0);
void FUN_00188cc0(void *rng, f32 *out) {
    f32 x;
    f32 y;
    f32 z;

    do {
        out[0] = 2.0f * FUN_00188c88(rng) - 1.0f;
        out[1] = 2.0f * FUN_00188c88(rng) - 1.0f;
        z = 2.0f * FUN_00188c88(rng) - 1.0f;
        x = out[0];
        y = out[1];
        out[2] = z;
    } while (x * x + y * y + z * z > 1.0f);
}
