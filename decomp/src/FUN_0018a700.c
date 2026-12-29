typedef int s32; typedef float f32;

extern f32 sqrtf(f32);

void FUN_0018a700(s32 ix, s32 iy, f32 *outX, f32 *outY)
{
    f32 x = (f32)(ix - 0x80) * 0.0078125f;
    f32 y = (f32)(iy - 0x80) * 0.0078125f;
    f32 len = sqrtf(x * x + y * y);
    f32 k;

    if (len < 0.32f) {
        *outX = 0.0f;
        *outY = 0.0f;
        return;
    }
    k = (1.0f - 0.32f / len) / 0.68f;
    *outX = x * k;
    *outY = y * k;
}
