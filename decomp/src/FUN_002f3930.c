typedef struct Self {
    char p0[0x490];
    int state;
} Self;

extern char D_003E8BE8[];
extern char D_003E8BF8[];
extern char D_003E8C08[];
extern char D_003E8C18[];
extern char D_003E8C28[];
extern char D_003E8C38[];
extern void FUN_002f33a8(char *);
extern int FUN_002f3338(void);
extern int FUN_002f3370(void);
extern int FUN_002cb710(float);
extern int FUN_002f64e8(Self *);
extern void FUN_002f5df0(Self *);

void FUN_002f3930(Self *self)
{
    int done = 0;

    if (self->state == 0x1E) {
        FUN_002f33a8(D_003E8BE8);
        if (FUN_002f3338()) {
            FUN_002f33a8(D_003E8BF8);
        }
    }
    if (FUN_002cb710(0.5f)) {
        done = FUN_002f64e8(self) == 0;
    }
    if (done) {
        FUN_002f5df0(self);
        if (FUN_002f3370()) {
            FUN_002f33a8(D_003E8C08);
            if (FUN_002f3338()) {
                FUN_002f33a8(D_003E8C18);
                FUN_002f33a8(D_003E8C28);
                FUN_002f33a8(D_003E8C38);
            }
        }
    }
}
