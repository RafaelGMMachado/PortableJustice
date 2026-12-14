struct O { char p[0x58]; };
extern struct O D_006C5258;
extern struct O D_006C52B0;
asm(".extern D_003FB348, 4");
extern int D_003FB348;
extern void FUN_0017c720(int *p);
extern void FUN_0017c738(int *p, int v);
extern struct O *FUN_0018b780(struct O *o, int a, int b, int c, int d, int e, int f, int g, float x, float y, float z, int h, int i, int j, int k, int l);

void FUN_0020c650(int construct, int priority)
{
    if (priority == 0xFFFF) {
        if (construct) {
            int one = 1;
            int two = 2;
            FUN_0017c720(&D_003FB348);
            FUN_0018b780(&D_006C5258, 0xFF, 0xFF, 0xFF, 0xA2, 0, 0, 0xFF, 15.0f, 33.0f, 0.0f, 0, one, two, 6, 0);
            FUN_0018b780(&D_006C52B0, 0x5C, 0x5C, 0x5C, 0x32, 0x5C, 0x5C, 0x5C, 30.0f, 20.0f, -2.0f, 0, one, 0, two, 0);
        } else {
            FUN_0017c738(&D_003FB348, 2);
        }
    }
}
