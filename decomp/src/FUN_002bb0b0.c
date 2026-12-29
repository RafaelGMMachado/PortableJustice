struct VEnt { short delta; short index; void *(*fn)(); };
struct V3 { float x, y, z; };
struct O { char pad[8]; struct V3 v; int flag; };

void FUN_002bb0b0(struct O *arg0, void *arg1) {
    void **temp_v0_2;
    void **temp_v0_3;
    void **temp_v0_4;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    temp_v0 = (*(void * *)((char *)arg1 + 0x0));
    temp_v0_2 = ((struct VEnt *)temp_v0)[36].fn((char *)arg1 + ((struct VEnt *)temp_v0)[36].delta);
    temp_v1 = *temp_v0_2;
    temp_v0_3 = ((struct VEnt *)temp_v1)[13].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[13].delta);
    temp_v1_2 = *temp_v0_3;
    temp_v0_4 = ((struct VEnt *)temp_v1_2)[11].fn((char *)temp_v0_3 + ((struct VEnt *)temp_v1_2)[11].delta);
    arg0->v = *(struct V3 *)temp_v0_4;
    arg0->flag = 1;
}
