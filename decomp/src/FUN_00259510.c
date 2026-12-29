#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntI { short delta; short index; int (*fn)(); };
struct VEntF { short delta; short index; float (*fn)(); };
typedef struct V3 { int x; int y; int z; } V3;
extern void *handle_target(void *p);
extern void FUN_001430c8(void *a, V3 *b, int c, float d);

void FUN_00259510(void *arg0, void *arg1) {
    void **temp_v0_2;
    void **temp_v0_4;
    void **temp_v0_6;
    void **temp_v0_7;
    void **temp_v0_8;
    void *temp_v0;
    void *temp_v0_5;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    short s0;
    V3 v;

    temp_v0 = *(void **)arg0;
    temp_v0_2 = ((struct VEnt *)temp_v0)[38].fn((char *)arg0 + ((struct VEnt *)temp_v0)[38].delta);
    temp_v1 = *temp_v0_2;
    if (((struct VEntI *)temp_v1)[10].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[10].delta) != 0
        || (temp_v0_4 = ((struct VEnt *)*(void **)arg0)[38].fn((char *)arg0 + ((struct VEnt *)*(void **)arg0)[38].delta),
            temp_v1_2 = *temp_v0_4,
            ((struct VEntI *)temp_v1_2)[9].fn((char *)temp_v0_4 + ((struct VEnt *)temp_v1_2)[9].delta) != 0)) {
        temp_v0_6 = ((struct VEnt *)*(void **)arg0)[38].fn((char *)arg0 + ((struct VEnt *)*(void **)arg0)[38].delta);
        temp_v1_3 = *temp_v0_6;
        temp_v0_7 = handle_target(((struct VEnt *)temp_v1_3)[6].fn((char *)temp_v0_6 + ((struct VEnt *)temp_v1_3)[6].delta));
        temp_v1_4 = *temp_v0_7;
        temp_v0_8 = ((struct VEnt *)temp_v1_4)[37].fn((char *)temp_v0_7 + ((struct VEnt *)temp_v1_4)[37].delta);
        temp_v1_5 = *temp_v0_8;
        ((struct VEnt *)temp_v1_5)[12].fn((char *)temp_v0_8 + ((struct VEnt *)temp_v1_5)[12].delta, arg1);
        return;
    }
    temp_v0_5 = *(void **)arg0;
    v = *(V3 *)((struct VEnt *)temp_v0_5)[1].fn((char *)arg0 + ((struct VEnt *)temp_v0_5)[1].delta);
    temp_v1_6 = *(void **)arg0;
    s0 = ((struct VEntI *)temp_v1_6)[3].fn((char *)arg0 + ((struct VEnt *)temp_v1_6)[3].delta) + 0x4000;
    temp_v1_7 = *(void **)arg0;
    FUN_001430c8(arg1, &v, s0, ((struct VEntF *)temp_v1_7)[15].fn((char *)arg0 + ((struct VEnt *)temp_v1_7)[15].delta));
}
