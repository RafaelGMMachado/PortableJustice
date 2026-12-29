typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_00335240(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0x60) = 0;
    *(u16 *)((u8 *)arg0 + 0x5A) =
        *(u16 *)((u8 *)arg0 + 0x58);
}
