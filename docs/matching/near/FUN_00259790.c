struct VEnt { short delta; short index; void *(*fn)(); };
typedef struct V3 { int x; int y; int z; } V3;
typedef struct M { int m[9]; V3 t; } M;
extern void FUN_0017e1f0(void *, void *, unsigned, void *, void *);
extern void FUN_00374bec(void *, int, int);
extern void FUN_00259510(void *, void *);
extern void FUN_00142640(void *, void *, void *);

static inline void clear_m(M *m) { FUN_00374bec(m, 0, 0x30); }

void FUN_00259790(void *arg0, unsigned arg1, V3 *arg2, V3 *arg3) {
    void **temp_v0_2;
    void **temp_v0_4;
    void **temp_v0_5;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_s0;
    V3 z;
    M buf;

    temp_v0 = (*(void * *)((char *)arg0 + 0x0));
    *arg2 = *(V3 *)((struct VEnt *)temp_v0)[1].fn((char *)arg0 + ((struct VEnt *)temp_v0)[1].delta);
    z.x = 0;
    z.y = 0;
    z.z = 0;
    *arg3 = z;
    if (arg1 < 0x20) {
        temp_v0_2 = (*(void * *)((char *)arg0 + 0x0));
        temp_v0_3 = ((struct VEnt *)temp_v0_2)[39].fn((char *)arg0 + ((struct VEnt *)temp_v0_2)[39].delta);
        temp_v1 = *(void **)temp_v0_3;
        temp_s0 = ((struct VEnt *)temp_v1)[2].fn((char *)temp_v0_3 + ((struct VEnt *)temp_v1)[2].delta);
        temp_v0_4 = (*(void * *)((char *)arg0 + 0x0));
        temp_v0_5 = ((struct VEnt *)temp_v0_4)[36].fn((char *)arg0 + ((struct VEnt *)temp_v0_4)[36].delta);
        temp_v1_2 = *(void **)temp_v0_5;
        temp_v1_3 = ((struct VEnt *)temp_v1_2)[8].fn((char *)temp_v0_5 + ((struct VEnt *)temp_v1_2)[8].delta);
        FUN_0017e1f0(temp_s0, ((struct VEnt *)*(void **)temp_v1_3)[11].fn((char *)temp_v1_3 + ((struct VEnt *)*(void **)temp_v1_3)[11].delta), arg1, arg2, arg3);
        clear_m(&buf);
        FUN_00259510(arg0, &buf);
        FUN_00142640(arg2, &buf, arg2);
        buf.t.x = 0;
        buf.t.y = 0;
        buf.t.z = 0;
        FUN_00142640(arg3, &buf, arg3);
    }
}
