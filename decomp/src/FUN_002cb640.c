struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntF { short delta; short index; void (*fn)(void *, float); };
extern void FUN_002ca790(void *, int, int);

void FUN_002cb640(void *arg0, int arg1, float k) {
    void **temp_v0_2;
    void **temp_v0_3;
    void **temp_v0_5;
    void **temp_v0_6;
    void *temp_v0;
    void *temp_v0_4;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_v0 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_2 = ((struct VEnt *)temp_v0)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0)[36].delta);
    temp_v1 = *temp_v0_2;
    temp_v0_3 = ((struct VEnt *)temp_v1)[13].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[13].delta);
    temp_v1_2 = *temp_v0_3;
    ((struct VEnt *)temp_v1_2)[12].fn((char *)temp_v0_3 + ((struct VEnt *)temp_v1_2)[12].delta, arg1);
    temp_v0_4 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_5 = ((struct VEnt *)temp_v0_4)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0_4)[36].delta);
    temp_v1_3 = *temp_v0_5;
    temp_v0_6 = ((struct VEnt *)temp_v1_3)[13].fn((char *)temp_v0_5 + ((struct VEnt *)temp_v1_3)[13].delta);
    temp_v1_4 = *temp_v0_6;
    ((struct VEntF *)temp_v1_4)[10].fn((char *)temp_v0_6 + ((struct VEntF *)temp_v1_4)[10].delta, k);
    FUN_002ca790(arg0, 2, 0);
}
