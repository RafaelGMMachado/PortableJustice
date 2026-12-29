struct R { char b0; unsigned char b1; unsigned char b2; char pad[0x75]; };
extern struct R D_003A5CE0[];
extern int FUN_001c0210(int);

int FUN_001c0230(int i)
{
    struct R *r = D_003A5CE0 + i;
    int v = r->b2;
    if (v == 0xFF)
        v = FUN_001c0210(i);
    return v;
}
