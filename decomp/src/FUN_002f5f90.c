typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
void FUN_002cb4d0(void *);                            /* extern */
extern s32 D_003FBD40;

void FUN_002f5f90(void *arg0) {
    void **temp_v0_2;
    void **temp_v0_3;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    (*(void * *)((char *)arg0 + 0x490)) = 0;
    (*(void * *)((char *)arg0 + 0x488)) = (void *)(__SIZE_TYPE__)(8);
    FUN_002cb4d0(arg0);
    temp_v0 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_2 = ((struct VEnt *)temp_v0)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0)[36].delta);
    temp_v1 = *temp_v0_2;
    temp_v0_3 = ((struct VEnt *)temp_v1)[7].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[7].delta);
    temp_v1_2 = *temp_v0_3;
    ((struct VEnt *)temp_v1_2)[6].fn((char *)temp_v0_3 + ((struct VEnt *)temp_v1_2)[6].delta, arg0, 1);
    D_003FBD40 = 1;
}