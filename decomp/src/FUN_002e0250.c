/* Destrutor do g++ 2.95 (hipótese): solta o recurso de +0x198, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
extern char D_003C4620[];
extern void FUN_002a4070(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);

struct Self {
    char *vtbl; /* 0x0 */
    char p4[404];
    int res; /* 0x198 */
};

void FUN_002e0250(struct Self *self, int flags)
{
    self->vtbl = D_003C4620;
    if (self->res != -1)
        FUN_001a4038(self->res);
    FUN_002a4070(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
