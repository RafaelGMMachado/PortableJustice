struct O { char p[0x58]; };
extern struct O D_006C4F98;
extern struct O D_006C4FF0;
asm(".extern D_003FB338, 4");
extern int D_003FB338;
extern void FUN_0017c720(int *p);
extern void FUN_0017c738(int *p, int v);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_00208c58(int construct, int priority)
{
    if (priority == 0xFFFF) {
        if (construct) {
            float z = 0.0f;
            int one = 1;
            int six = 6;
            FUN_0017c720(&D_003FB338);
            FUN_0018b780(&D_006C4F98, 0x64, 0x64, 0x96, 3, 0x64, 0x64, 0x80, 40.0f, 40.0f, z, -4, 0, one, six, 0);
            FUN_0018b780(&D_006C4FF0, 0xFF, 0x19, 0x19, 0x40, 0xFF, 0x19, 0x19, 60.0f, z, z, 0, 0, one, six, 0);
        } else {
            FUN_0017c738(&D_003FB338, 2);
        }
    }
}
