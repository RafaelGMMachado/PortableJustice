typedef struct Self { char pad[0x4BC]; int estado; } Self;
extern char D_003E83B0[];
extern char D_003E83C8[];
extern char D_003E83E0[];
void FUN_002cae10(Self *, char *);
int FUN_002cb490(Self *);

void FUN_002e7d50(Self *self) {
    if (self->estado == 0x32) {
        FUN_002cae10(self, D_003E83C8);
    }
    if (self->estado == 0x73) {
        FUN_002cae10(self, D_003E83E0);
    }
    if (FUN_002cb490(self)) {
        FUN_002cae10(self, D_003E83B0);
    }
}
