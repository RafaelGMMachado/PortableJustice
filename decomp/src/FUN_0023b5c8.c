typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
void FUN_0023b5c8(void *arg0) {
    s32 temp_v0;
    void **temp_v0_3;
    void **temp_v1;
    void *temp_a2;
    void *temp_v0_2;

    temp_v0 = (s32)(__SIZE_TYPE__)((*(void * *)((char *)arg0 + 0x3C)) + 1);
    (*(void * *)((char *)arg0 + 0x3C)) = (void *)(__SIZE_TYPE__)(temp_v0);
    if (temp_v0 >= 0xB) {
        (*(void * *)((char *)arg0 + 0x30)) = (void *)(__SIZE_TYPE__)(1);
    }
    temp_v1 = (*(void * *)((char *)arg0 + 0x10));
    temp_v0_2 = *temp_v1;
    temp_v0_3 = ((struct VEnt *)temp_v0_2)[39].fn((char *)temp_v1 + ((struct VEnt *)temp_v0_2)[39].delta);
    temp_a2 = *temp_v0_3;
    ((struct VEnt *)temp_a2)[9].fn((char *)temp_v0_3 + ((struct VEnt *)temp_a2)[9].delta, 1 << ((s32) (__SIZE_TYPE__)(*(void * *)((char *)arg0 + 0x3C)) >> 1), temp_a2);
}
