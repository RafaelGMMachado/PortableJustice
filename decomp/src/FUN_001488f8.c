extern void FUN_00148600(char *);
extern void FUN_001489b0(int, float, float, float, float, float, float, float, float, char *);

void FUN_001488f8(int a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7)
{
    char buf[0x200];
    FUN_00148600(buf);
    FUN_001489b0(a, f0, f1, f2, f3, f4, f5, f6, f7, buf);
}
