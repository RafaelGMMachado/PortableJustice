#include "../include/function_names.h"
extern void FUN_00106570(char *);
extern int lump_get_entry(char *, char *, int);
void FUN_002a40e0(char *self, char *arg1, short arg2)
{
    FUN_00106570(self + 0x13C);
    *(short *)(self + 0x160) = arg2;
    *(float *)(self + 0x14C) = 1.0f;
    *(float *)(self + 0x154) = 1.0f;
    *(int *)(self + 0x144) = lump_get_entry(self + 0x11C, arg1, 1);
    *(char *)(self + 0x140) = 1;
    *(int *)(self + 0x15C) = 0;
}
