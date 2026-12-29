typedef signed char s8; typedef unsigned char u8; typedef int s32;
extern s32 D_003FABF0;
extern s32 D_003FABCC;
extern s8 D_003FB1C8;
extern s8 D_003FB1C9;
extern s32 FUN_001ccca8(s32);

s32 FUN_001cd258(u8 *dst) {
    u8 *start = dst;
    s32 v[2];

    if (D_003FABF0 == 2) {
        v[1] = 0;
        v[0] = 0;
    } else if (D_003FABCC == 2) {
        v[0] = FUN_001ccca8(0);
        v[1] = FUN_001ccca8(1);
    } else {
        s32 t = D_003FB1C8 != 0;
        v[0] = t;
        v[1] = t ^ 1;
    }
    *dst = ((u8 *)v)[0]; dst++;
    *dst = ((u8 *)v)[4]; dst++;
    *dst = D_003FB1C8; dst++;
    *dst = D_003FB1C9; dst++;
    return dst - start;
}
