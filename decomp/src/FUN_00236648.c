typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(); };
void FUN_00236648(void *arg0) {
    void *temp_v0;

    (*(void * *)((char *)arg0 + 0x18)) = 0;
    temp_v0 = (*(void * *)((char *)arg0 + 0x2C));
    ((struct VEnt *)temp_v0)[2].fn((char *)arg0 + ((struct VEnt *)temp_v0)[2].delta);
}