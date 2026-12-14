extern int FUN_0017c808(int);
extern int FUN_0017c7e8(void *);

void FUN_00326988(char *self, int flags)
{
    int p;
    *(int *)(self + 0x28) = 0;
    *(int *)(self + 0x2C) = 0;
    p = *(int *)(self + 8);
    if (p) {
        FUN_0017c808(p);
        *(int *)(self + 8) = 0;
    }
    p = *(int *)(self + 0xC);
    if (p) {
        FUN_0017c808(p);
        *(int *)(self + 0xC) = 0;
    }
    p = *(int *)(self + 0x10);
    if (p) {
        FUN_0017c808(p);
        *(int *)(self + 0x10) = 0;
    }
    p = *(int *)(self + 0x14);
    if (p) {
        FUN_0017c808(p);
        *(int *)(self + 0x14) = 0;
    }
    if (flags & 1)
        FUN_0017c7e8(self);
}
