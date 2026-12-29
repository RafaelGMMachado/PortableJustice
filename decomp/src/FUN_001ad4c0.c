typedef int s32;
struct A { char c[0x708]; };
struct B { char c[0x17]; };
extern struct A D_003A5CE0;
extern struct B D_003A63E8;
s32 FUN_001ad4c0(char *d)
{
    char *s = d;
    D_003A5CE0 = *(struct A *)d;
    d += 0x708;
    D_003A63E8 = *(struct B *)d;
    d += 0x17;
    return d - s;
}
