typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Node__FUN_002fe240 { struct Node__FUN_002fe240 *next; };
extern struct Node__FUN_002fe240 *D_003FBDA0;
s32 FUN_00135ee8(s32, s32);                             /* extern */

void FUN_002fe270(void) {
    s32 var_a0;
    struct Node__FUN_002fe240 *var_s0;

    var_s0 = D_003FBDA0;
    if (var_s0 != 0) {
        do {
            var_a0 = (*(s32 *)((char *)var_s0 + 0xC));
            FUN_00135ee8(var_a0, 1);
            var_s0 = var_s0->next;
        } while (var_s0 != 0);
    }
}
