struct S14 { char c[14]; };
struct Buf { struct S14 s; char z[2]; };
extern struct S14 D_003E6F98;
extern void FUN_00374bec(char *, int, int);
extern void FUN_002cae10(void *, struct Buf *);
extern void FUN_002cac98(void *);

void FUN_002cb3a8(void *o, int n)
{
    struct Buf b;
    b.s = D_003E6F98;
    FUN_00374bec(b.z, 0, 2);
    b.s.c[12] = n + 0x31;
    FUN_002cae10(o, &b);
    FUN_002cac98(o);
}
