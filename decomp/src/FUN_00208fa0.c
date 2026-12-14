/* Destrutor do g++ 2.95 (hipótese): marca +0x24 se o dono tem +0x3DC, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
extern char D_003B9550[];
extern void FUN_0019f3d0(void *, int);
extern void FUN_0017b3b0(void *);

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
};

void FUN_00208fa0(struct Self *self, int flags)
{
    self->vtbl = D_003B9550;
    if (self->dono->x3DC != 0)
        self->x24 = 10;
    FUN_0019f3d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
