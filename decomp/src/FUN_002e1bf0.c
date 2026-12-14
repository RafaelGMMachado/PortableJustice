/* Destrutor do g++ 2.95 (hipótese): desconta do contador global e destrói o sprite de +0x118, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
extern char D_003C4330[];
extern void FUN_0026c598(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_002bf190(void *, int);

struct Cont {
    char p0[0x4A0];
    int n;
};
extern struct { struct Cont *p; } D_003F9AB0;

struct Self {
    char *vtbl; /* 0x0 */
    char p4[276];
    char spr[4]; /* 0x118 */
};

void FUN_002e1bf0(struct Self *self, int flags)
{
    self->vtbl = D_003C4330;
    if (D_003F9AB0.p != 0)
        D_003F9AB0.p->n--;
    FUN_002bf190(self->spr, 2);
    FUN_0026c598(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
