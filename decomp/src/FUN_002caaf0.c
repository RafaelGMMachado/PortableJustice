#include "../include/function_names.h"
struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntI { short delta; short index; void (*fn)(void *, int); };
typedef struct T { char p[0x6C]; int f6c; char q[0x48]; } T;
extern T D_006C2D60[];
extern void handle_set(void *, int);
extern void FUN_002cc2f0(void *);
extern void FUN_002cc798(void *);

void FUN_002caaf0(void *arg0, int arg1) {
    void **a2;
    void **a3;
    void **a4;
    void **b2;
    void **b3;
    void **c2;
    void **c3;
    void *a0;
    void *a1;
    void *a5;
    void *a6;
    void *a7;
    void *a8;
    void *a9;
    void *b0;
    void *b1;
    void *c0;
    void *c1;
    void *s0;

    a0 = *(void **)arg0;
    a2 = ((struct VEnt *)a0)[36].fn((char *)arg0 + ((struct VEnt *)a0)[36].delta);
    a1 = *(void **)a2;
    a3 = ((struct VEnt *)a1)[9].fn((char *)a2 + ((struct VEnt *)a1)[9].delta);
    a5 = *(void **)a3;
    s0 = ((struct VEnt *)a5)[6].fn((char *)a3 + ((struct VEnt *)a5)[6].delta);
    a6 = *(void **)s0;
    ((struct VEntI *)a6)[12].fn((char *)s0 + ((struct VEnt *)a6)[12].delta, 1);
    a7 = *(void **)s0;
    ((struct VEntI *)a7)[14].fn((char *)s0 + ((struct VEnt *)a7)[14].delta, 2);
    a8 = *(void **)s0;
    ((struct VEntI *)a8)[16].fn((char *)s0 + ((struct VEnt *)a8)[16].delta, 2);
    a9 = *(void **)s0;
    a4 = ((struct VEnt *)a9)[6].fn((char *)s0 + ((struct VEnt *)a9)[6].delta);
    if (arg1 == 3) {
        FUN_002cc2f0(arg0);
        goto tail;
    }
    if ((unsigned)arg1 < 2) {
        handle_set(a4, D_006C2D60[arg1].f6c);
tail:
        b0 = *(void **)arg0;
        b2 = ((struct VEnt *)b0)[36].fn((char *)arg0 + ((struct VEnt *)b0)[36].delta);
        b1 = *(void **)b2;
        b3 = ((struct VEnt *)b1)[9].fn((char *)b2 + ((struct VEnt *)b1)[9].delta);
        b1 = *(void **)b3;
        ((struct VEntI *)b1)[7].fn((char *)b3 + ((struct VEnt *)b1)[7].delta, 0x14);
        return;
    }
    if (arg1 < 0) {
        FUN_002cc798(arg0);
        c0 = *(void **)arg0;
        c2 = ((struct VEnt *)c0)[36].fn((char *)arg0 + ((struct VEnt *)c0)[36].delta);
        c1 = *(void **)c2;
        c3 = ((struct VEnt *)c1)[9].fn((char *)c2 + ((struct VEnt *)c1)[9].delta);
        c1 = *(void **)c3;
        ((struct VEntI *)c1)[7].fn((char *)c3 + ((struct VEnt *)c1)[7].delta, 0x11);
    }
}
