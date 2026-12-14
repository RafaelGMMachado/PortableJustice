struct R { char b0; unsigned char b1; unsigned char b2; char pad[0x75]; };
extern struct R D_003A5CE0[];
extern void FUN_001c0210(int);

void FUN_001c0230(int i)
{
    struct R *r = D_003A5CE0 + i;
    if (r->b2 == 0xFF)
        FUN_001c0210(i);
}
