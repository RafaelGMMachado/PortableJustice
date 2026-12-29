extern void *FUN_0016df08(void *, int);
extern void FUN_0016b9f0(void *, int);
extern void FUN_0016ba78(void *, float);
extern void FUN_0016ec38(void *, int);
struct S { char pad[228]; void *e[1]; };
void FUN_003116d0(struct S *o, int i, int mode) {
    if (mode == 1) {
        void *p = FUN_0016df08(o->e[i], 3);
        FUN_0016b9f0(p, 15);
        FUN_0016ba78(p, 5.0f);
    } else {
        FUN_0016ec38(o->e[i], 4);
    }
}
