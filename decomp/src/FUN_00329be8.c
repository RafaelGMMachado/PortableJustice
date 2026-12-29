/* O x e o y chegam em $f12 e $f13 e seguem intactos para o outro método; o PC precisa repassar os dois. */
#include "../include/function_names.h"
#ifdef __mips__
#define METHOD_PARAMS
#define EXTRA_PARAMS
#define EXTRA_ARGS
#else
#define METHOD_PARAMS void *, float, float
#define EXTRA_PARAMS , f32 x, f32 y
#define EXTRA_ARGS , x, y
#endif
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(METHOD_PARAMS); };
void FMorph_v6(void *arg0 EXTRA_PARAMS) {
    void *temp_v0;
    void *temp_v1;

    if ((*(void * *)((char *)arg0 + 0x38)) == 0) {
        temp_v1 = (*(void * *)((char *)arg0 + 0x1C8));
        temp_v0 = (*(void * *)((char *)temp_v1 + 0x2C));
        ((struct VEnt *)temp_v0)[6].fn((char *)temp_v1 + ((struct VEnt *)temp_v0)[6].delta EXTRA_ARGS);
    }
}