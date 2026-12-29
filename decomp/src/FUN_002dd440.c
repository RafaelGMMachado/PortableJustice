typedef struct Sub { char pad[0x64]; int f64; } Sub;
typedef struct Self {
    char pad[0x488];
    int f488;
    int pad48c;
    int f490;
    int pad494;
    int f498;
    char pad49c[8];
    int f4A4;
    char pad4a8[8];
    int f4B0;
    char pad4b4[0x58];
    Sub *f50C;
} Self;
extern char D_003E7990[];
void FUN_002cc798(Self *);
void FUN_002caaf0(Self *, int);
void FUN_002cb4d0(Self *);
void FUN_002cae10(Self *, char *);
void FUN_002cc230(Self *, int);

void FUN_002dd440(Self *self) {
    self->f488 = 0xE;
    self->f4A4++;
    self->f490 = 0;
    self->f4B0 = 0;
    self->f498 = 0;
    self->f50C->f64 = 0;
    FUN_002cc798(self);
    FUN_002caaf0(self, -1);
    FUN_002cb4d0(self);
    FUN_002cae10(self, D_003E7990);
    FUN_002cc230(self, 1);
}
