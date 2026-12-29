struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntI { short delta; short index; int (*fn)(); };
struct VEntF { short delta; short index; float (*fn)(); };
typedef struct V3 { int x; int y; int z; } V3;
extern void FUN_0017e2c0(void *, V3 *, int, void *, unsigned, V3 *, int, float);

V3 FUN_001894d0(void *arg0, unsigned arg1) {
    void **temp_v0_2;
    void **temp_v0_4;
    void **temp_v0_5;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *s4;
    void *s1;
    int s2;
    V3 r;
    V3 loc;

    r.x = 0;
    r.y = 0;
    r.z = 0;
    temp_v0 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_2 = ((struct VEnt *)temp_v0)[39].fn((char *)arg0 + ((struct VEnt *)temp_v0)[39].delta);
    temp_v1 = *(void **)temp_v0_2;
    s4 = ((struct VEnt *)temp_v1)[2].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[2].delta);
    temp_v1_2 = (*(void * *)((char *)arg0 + 0x0));
    loc = *(V3 *)((struct VEnt *)temp_v1_2)[1].fn((char *)arg0 + ((struct VEnt *)temp_v1_2)[1].delta);
    temp_v1_3 = (*(void * *)((char *)arg0 + 0x0));
    s2 = ((struct VEntI *)temp_v1_3)[3].fn((char *)arg0 + ((struct VEnt *)temp_v1_3)[3].delta);
    temp_v1_4 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_4 = ((struct VEnt *)temp_v1_4)[36].fn((char *)arg0 + ((struct VEnt *)temp_v1_4)[36].delta);
    temp_v0_3 = *(void **)temp_v0_4;
    temp_v0_5 = ((struct VEnt *)temp_v0_3)[8].fn((char *)temp_v0_4 + ((struct VEnt *)temp_v0_3)[8].delta);
    temp_v1_5 = *(void **)temp_v0_5;
    s1 = ((struct VEnt *)temp_v1_5)[11].fn((char *)temp_v0_5 + ((struct VEnt *)temp_v1_5)[11].delta);
    temp_v1 = (*(void * *)((char *)arg0 + 0x0));
    FUN_0017e2c0(s4, &loc, s2, s1, arg1, &r, 0, ((struct VEntF *)temp_v1)[15].fn((char *)arg0 + ((struct VEnt *)temp_v1)[15].delta));
    return r;
}
