extern char D_003BCF48[];
extern void FUN_0026ffd8(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_002bf3d8(char *, int);

void FUN_00271e10(char *self, int flags)
{
    *(char **)(self + 0) = D_003BCF48;
    FUN_002bf3d8((void *)((char *)self + 0x288), 2);
    FUN_002bf3d8((void *)((char *)self + 0x258), 2);
    FUN_002bf3d8(self + 0x228, 2);
    FUN_0026ffd8(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
