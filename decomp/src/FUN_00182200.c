typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct N__FUN_00182690 { struct N__FUN_00182690 *next; struct N__FUN_00182690 **pprev; };
asm(".extern D_003FAF60, 4");
extern struct N__FUN_00182690 *D_003FAF60;
extern char D_005CE970[];
extern char D_005DCA70[];

void FUN_00182200(void) {
    s32 i, j;
    for (j = 0; j < 0x78; j++) {
        for (i = 0; i < 0x78; i++) {
            *(s32 *)(D_005CE970 + i * 4 + j * 0x1E0) = 0;
            *(s32 *)(D_005DCA70 + i * 4 + j * 0x1E0) = 0;
        }
    }
    D_003FAF60 = 0;
}
