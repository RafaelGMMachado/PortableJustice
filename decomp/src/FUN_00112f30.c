#include "../include/function_names.h"
struct Vec { int a; int b; int c; } __attribute__((packed, aligned(4)));
extern void gs_send_registers(void *, int, int, struct Vec *, char *, int, int, int, int);

void FUN_00112f30(char *self, struct Vec *src, int mode)
{
    struct Vec v = *src;
    gs_send_registers(*(void **)(self + 0x3A0), *(int *)(self + 0x3A4), mode, &v, self + 0x300, 0, -1, 0, 0);
}
