typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002caaf0(void *, int);
struct S__FUN_002cdbd0;
void FUN_002cdbd0(struct S__FUN_002cdbd0 *a0, int a1);
struct S__FUN_002cdbd0 {
    /* 0x000 */ char pad0[0x504];
    /* 0x504 */ s32 unk504;                         /* inferred */
    /* 0x508 */ s32 unk508;                         /* inferred */
    /* 0x50C */ s32 a;
    /* 0x510 */ s32 b;
    /* 0x514 */ s32 unk514;                         /* inferred */
    /* 0x518 */ s32 c;
};                                                  /* size = 0x51C */

void FUN_002cedd0(struct S__FUN_002cdbd0 *arg0, s32 arg1) {
    (*(s32 *)((char *)arg0 + 0x524)) = arg1;
    if (arg1 >= 8) {
        (*(s32 *)((char *)arg0 + 0x524)) = 7;
    }
    FUN_002caaf0(arg0, 3);
    (*(s32 *)((char *)arg0 + 0x514)) = 0;
    (*(s32 *)((char *)arg0 + 0x508)) = (*(s32 *)((char *)arg0 + 0x504));
    (*(s32 *)((char *)arg0 + 0x504)) = 4;
    FUN_002cdbd0(arg0, 1);
}