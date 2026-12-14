struct VEnt { short delta; short index; void *(*fn)(); };
extern void FUN_00256c10(void *, int, int, int);

void FUN_002586b8(void *arg0, int arg1, int arg2) {
    void **temp_v0_2;
    void **temp_v0_4;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    char unused[16];

    temp_v0 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_2 = ((struct VEnt *)temp_v0)[40].fn((char *)arg0 + ((struct VEnt *)temp_v0)[40].delta);
    temp_v1 = *temp_v0_2;
    ((struct VEnt *)temp_v1)[4].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[4].delta, arg0);
    temp_v0_3 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_4 = ((struct VEnt *)temp_v0_3)[42].fn((char *)arg0 + ((struct VEnt *)temp_v0_3)[42].delta);
    temp_v1_2 = *temp_v0_4;
    ((struct VEnt *)temp_v1_2)[7].fn((char *)temp_v0_4 + ((struct VEnt *)temp_v1_2)[7].delta);
    FUN_00256c10(arg0, 0, arg1, arg2);
}
