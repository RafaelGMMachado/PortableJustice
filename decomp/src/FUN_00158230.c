typedef int s32; typedef short s16; typedef float f32;
extern char D_005729E0[];
extern char D_00572A38[];
extern void FUN_00172018(s16 *);
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);

void FUN_00158230(s32 r0, s32 g0, s32 b0, s32 unused, s32 r1, s32 g1, s32 b1)
{
    s16 col[4];

    FUN_00172018(col);
    FUN_0018b530(D_005729E0, r0, g0, b0, 0x32, r1, g1, b1, 40.6f, 20.5f, -2.0f, 0, 2, 0, 2, 0);
    FUN_0018b530(D_00572A38, r0 >> 1, g0 >> 1, b0 >> 1, 0x32, r1 >> 1, g1 >> 1, b1 >> 1, 40.6f, 20.5f, -2.0f, 0, 2, 0, 2, 0);
}
