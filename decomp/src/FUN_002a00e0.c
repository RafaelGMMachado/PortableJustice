struct Vec { int a; int b; int c; } __attribute__((packed, aligned(4)));
extern char D_003E5108[], D_003E5118[], D_003E5128[], D_003BF918[];
extern void FUN_0029e230(float, int *, struct Vec *, char *, char *, char *, int, int, int);

int *FUN_002a00e0(int *self, struct Vec *src, int mode)
{
    struct Vec v = *src;
    FUN_0029e230(1.25f, self, &v, D_003E5108, D_003E5118, D_003E5128, mode, 0x810A, 0);
    *(char **)self = D_003BF918;
    return self;
}
