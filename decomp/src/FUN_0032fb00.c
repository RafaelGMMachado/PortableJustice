typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_00331630(void *);
s32 FUN_00328408(void *);
s32 FUN_00331be8(void *);

void FUN_0032fb00(void **arg0) {
    char *p;

    p = (char *)*arg0;
    if (p != 0) {
        do {
            FUN_00328408(*(void **)p);
            FUN_00331630(*(void **)((char *)*(void **)p + 8));
            FUN_00331be8(*(void **)((char *)*(void **)p + 0xC));
            p = *(char **)(p + 0x48);
        } while (p != 0);
    }
}
