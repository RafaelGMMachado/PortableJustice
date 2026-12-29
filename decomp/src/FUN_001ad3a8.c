typedef int s32;
struct A { char c[0x708]; };
struct B { char c[0x17]; };
extern struct A D_003A5CE0;
extern struct B D_003A63E8;
s32 FUN_001ad3a8(char *d)
{
    char *s = d;
    *(struct A *)d = D_003A5CE0;
    d += 0x708;
    *(struct B *)d = D_003A63E8;
    d += 0x17;
    return d - s;
}
