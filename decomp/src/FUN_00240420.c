extern int D_003FB500;
extern char D_006C68A8[];
extern char D_006C6900[];
extern void FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void *FUN_0018b780(void *, int, int, int, int, int, int, int, float, float, float, int, int, int, int, int);
asm(".extern D_003FB500, 4");

void FUN_00240420(int construct, int priority)
{
    if (priority == 0xFFFF) {
        if (construct) {
            FUN_0017c720(&D_003FB500);
            FUN_0018b780(D_006C68A8, 100, 255, 0, 5, 0, 0, 64, 66.0f, 140.0f, 0.0f, 0, 1, 0, 2, 0);
            FUN_0018b780(D_006C6900, 100, 255, 0, 5, 0, 0, 64, 58.0f, 37.0f, 0.0f, 0, 1, 1, 6, 0);
        } else {
            FUN_0017c738(&D_003FB500, 2);
        }
    }
}
