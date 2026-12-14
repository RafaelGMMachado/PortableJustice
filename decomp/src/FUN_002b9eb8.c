typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
extern char D_003E5FF0[]; /* deduzido */
void FUN_00380ec0(int a0, int a1, ...);
s32 FUN_002b9eb8(void *arg0) {
    u16 temp_v1;

    temp_v1 = (*(s32 *)((char *)arg0 + 0xA));
    if (temp_v1 & 8) {
        if (!(temp_v1 & 0x10)) {
            return 0x10;
        }
        if (!(temp_v1 & 0x20)) {
            return 0x20;
        }
        if (!(temp_v1 & 0x8000)) {
            return 0x8000;
        }
        FUN_00380ec0(0x1000, (s32) (__SIZE_TYPE__)D_003E5FF0);
        goto block_8;
    }
block_8:
    return 8;
}
