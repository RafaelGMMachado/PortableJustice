extern char D_003C4ED0[];
extern void FUN_001887d0(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf3d8(char *, int);

extern void FUN_00108510(void *, int);
extern void FUN_002bf9a0(void *, int);
extern void FUN_002bd870(void *, int);
void FUN_002f7700(char *self, int flags)
{
    *(char **)(self + 0) = D_003C4ED0;
    FUN_00108510((void *)((char *)self + 0x3E0), 2);
    FUN_002bd870((void *)((char *)self + 0x104), 2);
    FUN_002bf9a0((void *)((char *)self + 0xF8), 2);
    FUN_002bf3d8(self + 0xC8, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
