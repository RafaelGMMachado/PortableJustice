extern int FUN_00188fc8(char *);
extern void FUN_00188fd0(char *, int);

void FUN_0029d108(char *o, int v)
{
    *(char *)(o + 0x182) = v;
    *(int *)(o + 0x134) |= 0x20;
    FUN_00188fd0(o, FUN_00188fc8(o) | 0x4000000);
}
