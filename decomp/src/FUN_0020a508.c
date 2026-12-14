/* Destrutor do g++ 2.95 (hipótese): marca +0x24 se o dono tem +0x3DC, destrói +0x54 e +0x44, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
extern char D_003B95E8[];
extern void FUN_0019f3d0(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00196ee8(void *, int);
extern void FUN_00174b78(void *);

struct Dono {
    char p0[0x3DC];
    int x3DC;
};

struct Self {
    char p0[16];
    struct Dono *dono; /* 0x10 */
    char p14[16];
    int x24; /* 0x24 */
    char p28[4];
    char *vtbl; /* 0x2C */
    char p30[20];
    char x44[0x10]; /* 0x44 */
    char x54[4]; /* 0x54 */
};

void FUN_0020a508(struct Self *self, int flags)
{
    self->vtbl = D_003B95E8;
    if (self->dono->x3DC != 0)
        self->x24 = 10;
    FUN_00196ee8(self->x54, 2);
    FUN_00174b78(self->x44);
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
