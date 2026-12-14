extern int D_003FB9B8;
extern float D_003F9768[];
extern char D_006C7918[];
extern char D_006C7970[];
extern void FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void *FUN_0018b780(void *, int, int, int, int, int, int, int, float, float, float, int, int, int, int, int);
asm(".extern D_003FB9B8, 4");

void FUN_002781a0(int construct, int priority)
{
    float z;
    if (priority == 0xFFFF) {
        if (construct) {
            FUN_0017c720(&D_003FB9B8);
            FUN_0018b780(D_006C7918, 200, 200, 150, 300, 200, 175, 100, 2.0f, 5.0f, -20.0f, 0, 1, 2, 2, 0);
            z = D_003F9768[0];
            FUN_0018b780(D_006C7970, 228, 150, 150, 150, 255, 0, 0, -8.0f, 15.0f, z, 0, 2, 2, 6, 0);
        } else {
            FUN_0017c738(&D_003FB9B8, 2);
        }
    }
}
