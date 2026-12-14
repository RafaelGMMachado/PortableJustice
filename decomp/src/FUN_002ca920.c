typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
void FUN_002ca920(void **arg0) {
    void **temp_v0_2;
    void **temp_v0_3;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    temp_v0 = *arg0;
    temp_v0_2 = ((struct VEnt *)temp_v0)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0)[36].delta);
    temp_v1 = *temp_v0_2;
    temp_v0_3 = ((struct VEnt *)temp_v1)[9].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[9].delta);
    temp_v1_2 = *temp_v0_3;
    ((struct VEnt *)temp_v1_2)[7].fn((char *)temp_v0_3 + ((struct VEnt *)temp_v1_2)[7].delta, 0x24);
}