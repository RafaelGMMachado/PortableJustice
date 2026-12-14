extern char D_003E8D20[];
extern char D_003E8D30[];
extern char D_003E8CE0[];
extern char D_003E8E08[];
extern void FUN_001a5bd0(char *);
extern void FUN_001a5a88(char *, char *, char *, float);
extern void FUN_002cae10(char *, char *);
extern int FUN_002f3338(void);
extern void FUN_002f33a8(char *);

void FUN_002f5df0(char *self)
{
    *(int *)(self + 0x490) = 0;
    *(int *)(self + 0x4CC) = 0;
    *(int *)(self + 0x488) = 7;
    FUN_001a5bd0(self + 0x59C);
    FUN_001a5a88(D_003E8D20, D_003E8D30, self, 1.0f);
    FUN_002cae10(self, D_003E8CE0);
    if (*(int *)(self + 0x4A0) == 1 && FUN_002f3338())
        FUN_002f33a8(D_003E8E08);
}
