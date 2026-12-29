typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern s32 D_003FABF0;
extern s8 D_003FB1C8;
extern s8 D_003FB1C9;
void FUN_001cccc8(int);
void FUN_001ccd58(int);

/* Le 4 bytes do comando (herois controlados) e avisa cada lado. O asm vazio impede o ultimo store no delay slot. */
s32 FUN_001cd318(s8 *arg0) {
    s8 *start = arg0;
    s32 v[2];
    s32 n;
    s32 a;
    s32 b;
    s32 mode = D_003FABF0;

    arg0++; a = arg0[-1] != 0; v[0] = a;
    arg0++; b = arg0[-1] != 0; v[1] = b;
    arg0++; { s32 c = arg0[-1]; D_003FB1C8 = c; }
    arg0++; { s32 c = arg0[-1]; D_003FB1C9 = c; }
    asm("" : "=m"(D_003FB1C9) : "m"(D_003FB1C9));
    n = (a ^ 1) + (b ^ 1);
    if (mode == 2) {
        if (n != mode) {
            if (a != 0) v[0] = 0; else v[1] = 0;
        }
    } else {
        if (n != 1) {
            if (b == 0) {
                v[1] = 1;
                D_003FB1C8 = 0;
            } else {
                v[0] = 1;
                D_003FB1C8 = 1;
            }
            D_003FB1C9 = D_003FB1C8 == 0;
        }
    }
    if (v[0] != 0) FUN_001cccc8(0); else FUN_001ccd58(0);
    if (v[1] != 0) FUN_001cccc8(1); else FUN_001ccd58(1);
    return arg0 - start;
}
