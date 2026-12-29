struct VEnt { short delta; short index; void *(*fn)(); };
struct V3 { float x, y, z; };
extern int FUN_002ca5a0(void *, struct V3 *);

int FUN_002ca338(void *arg0) {
    void **temp_v0_2;
    void **temp_v0_3;
    void **temp_v0_4;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    struct V3 v;

    temp_v0 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_2 = ((struct VEnt *)temp_v0)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0)[36].delta);
    temp_v1 = *temp_v0_2;
    temp_v0_3 = ((struct VEnt *)temp_v1)[9].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[9].delta);
    temp_v1_2 = *temp_v0_3;
    temp_v0_4 = ((struct VEnt *)temp_v1_2)[6].fn((char *)temp_v0_3 + ((struct VEnt *)temp_v1_2)[6].delta);
    temp_v1_3 = *temp_v0_4;
    v = *(struct V3 *)((struct VEnt *)temp_v1_3)[8].fn((char *)temp_v0_4 + ((struct VEnt *)temp_v1_3)[8].delta);
    return FUN_002ca5a0(arg0, &v);
}
