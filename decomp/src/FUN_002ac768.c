/* Destrutor do g++ 2.95 (hipótese): solta o recurso de +0x118 e o sprite de +0x11C, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
extern char D_003C1C08[];
extern void FUN_0026c598(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);
extern void FUN_002bf190(void *, int);

struct Self {
    char *vtbl; /* 0x0 */
    char p4[276];
    int res; /* 0x118 */
    char spr[4]; /* 0x11C */
};

void FUN_002ac768(struct Self *self, int flags)
{
    self->vtbl = D_003C1C08;
    if (self->res != -1)
        FUN_001a4038(self->res);
    FUN_002bf190(self->spr, 2);
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
