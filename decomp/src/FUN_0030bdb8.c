/* Destrutor do g++ 2.95 (hipótese): solta o recurso de +0x198, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
extern char D_003C6250[];
extern void FUN_002a8e38(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);

struct Self {
    char *vtbl; /* 0x0 */
    char p4[0x124];
    int res; /* 0x198 */
};

extern void FUN_001a5b18(void *, int);
extern void FUN_002bf9a0(void *, int);
extern void FUN_002bf3d8(void *, int);
void FUN_0030bdb8(struct Self *self, int flags)
{
    self->vtbl = D_003C6250;
    if (self->res != -1)
        FUN_001a4038(self->res);
    FUN_001a5b18((void *)((char *)self + 0x12C), 2);
    FUN_002bf9a0((void *)((char *)self + 0xE8), 2);
    FUN_002bf3d8((void *)((char *)self + 0xB8), 2);
    FUN_002a8e38(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
