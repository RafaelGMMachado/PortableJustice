#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntF { short delta; short index; void (*fn)(void *, float); };
struct VEntI { short delta; short index; void (*fn)(void *, int); };
typedef struct T { char p[0x6C]; int f6c; char q[0x48]; } T;
extern T D_006C2D60[];
extern void handle_set(void *, int);
extern void FUN_002cc2f0(void *);
extern void FUN_002ca738(void *);

void FUN_002ca790(void *arg0, int arg1, int arg2) {
    void **temp_v0_2;
    void **temp_v0_3;
    void **temp_v0_4;
    void **temp_v0_5;
    void **temp_v0_6;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *s0;
    int s3 = 2;
    int s4 = 0x21;

    if (arg2) s3 = 6;
    if (arg1 != 2) {
        s4 = 1;
        temp_v0 = *(void **)arg0;
        temp_v0_2 = ((struct VEnt *)temp_v0)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0)[36].delta);
        temp_v1 = *(void **)temp_v0_2;
        temp_v0_3 = ((struct VEnt *)temp_v1)[13].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[13].delta);
        temp_v1_2 = *(void **)temp_v0_3;
        ((struct VEntF *)temp_v1_2)[10].fn((char *)temp_v0_3 + ((struct VEnt *)temp_v1_2)[10].delta, 2000.0f);
    }
    temp_v0 = *(void **)arg0;
    temp_v0_4 = ((struct VEnt *)temp_v0)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0)[36].delta);
    temp_v1_3 = *(void **)temp_v0_4;
    temp_v0_5 = ((struct VEnt *)temp_v1_3)[9].fn((char *)temp_v0_4 + ((struct VEnt *)temp_v1_3)[9].delta);
    temp_v1_4 = *(void **)temp_v0_5;
    s0 = ((struct VEnt *)temp_v1_4)[6].fn((char *)temp_v0_5 + ((struct VEnt *)temp_v1_4)[6].delta);
    temp_v1_5 = *(void **)s0;
    ((struct VEntI *)temp_v1_5)[12].fn((char *)s0 + ((struct VEnt *)temp_v1_5)[12].delta, s4);
    temp_v1_5 = *(void **)s0;
    ((struct VEntI *)temp_v1_5)[14].fn((char *)s0 + ((struct VEnt *)temp_v1_5)[14].delta, 2);
    temp_v1_5 = *(void **)s0;
    ((struct VEntI *)temp_v1_5)[16].fn((char *)s0 + ((struct VEnt *)temp_v1_5)[16].delta, s3);
    temp_v1_5 = *(void **)s0;
    temp_v0_6 = ((struct VEnt *)temp_v1_5)[6].fn((char *)s0 + ((struct VEnt *)temp_v1_5)[6].delta);
    if ((unsigned)arg1 < 2) {
        handle_set(temp_v0_6, D_006C2D60[arg1].f6c);
    } else if (arg1 == 3) {
        FUN_002cc2f0(arg0);
    }
    FUN_002ca738(arg0);
}
