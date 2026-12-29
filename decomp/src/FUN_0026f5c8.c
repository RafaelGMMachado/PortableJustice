#include "../include/common.h"

struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntI { short delta; short index; s32 (*fn)(); };
struct VEntQ { short delta; short index; void *(*fn)(void *, u64); };

struct Obj {
    void *vt;
    char pad[0x54];
    u64 q;
};

s32 FUN_0026f5c8(struct Obj *arg0) {
    s32 temp_s1;
    void **temp_v0_2;
    void **temp_v0_4;
    void **temp_v0_5;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v0 = arg0->vt;
    temp_v0_2 = ((struct VEnt *)temp_v0)[39].fn((char *)arg0 + ((struct VEnt *)temp_v0)[39].delta);
    temp_v1 = *temp_v0_2;
    temp_s1 = ((struct VEntI *)temp_v1)[8].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[8].delta);
        if (arg0->q == 0) {
        temp_v0_4 = ((struct VEnt *)arg0->vt)[39].fn((char *)arg0 + ((struct VEnt *)arg0->vt)[39].delta);
        temp_v1_2 = *temp_v0_4;
        ((struct VEnt *)temp_v1_2)[9].fn((char *)temp_v0_4 + ((struct VEnt *)temp_v1_2)[9].delta, 8);
    } else {
        temp_v0_5 = ((struct VEnt *)arg0->vt)[39].fn((char *)arg0 + ((struct VEnt *)arg0->vt)[39].delta);
        temp_v1_3 = *temp_v0_5;
        ((struct VEntQ *)temp_v1_3)[7].fn((char *)temp_v0_5 + ((struct VEnt *)temp_v1_3)[7].delta, arg0->q);
    }
    return temp_s1;
}
