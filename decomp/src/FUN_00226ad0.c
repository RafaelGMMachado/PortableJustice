/* Destrutor do g++ 2.95 (hipótese): solta o par de +0x58 e +0x5C, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
extern char D_003BA540[];
extern void FUN_0019f3d0(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001087f8(int, int);

struct Self {
    char p0[44];
    char *vtbl; /* 0x2C */
    char p30[40];
    int b; /* 0x58 */
    int a; /* 0x5C */
};

void FUN_00226ad0(struct Self *self, int flags)
{
    self->vtbl = D_003BA540;
    if (self->b != 0)
        FUN_001087f8(self->a, self->b);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
