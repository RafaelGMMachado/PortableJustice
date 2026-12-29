typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct E__FUN_00193830 { float a; float b; int c; };
struct O__FUN_00193830 { char pad[8]; void *p; int c; int n; int d; int e; struct E__FUN_00193830 v[1]; };
void FUN_00193830(struct O__FUN_00193830 *a0);

void FUN_00193d90(char *arg0) {
    s32 i;
    for (i = 0; i < 15; ) {
        FUN_00193830((struct O__FUN_00193830 *)(*(char **)arg0 + i * 220));
        i++;
    }
}
