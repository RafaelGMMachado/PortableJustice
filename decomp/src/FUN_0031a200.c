#define HW(a) ((volatile int *)((volatile char *)0 + (a)))

extern char D_003A3D20[];
void FUN_0031a200(void)
{
    volatile int *r = HW(0x1000E010);
    if (*r & 0x10000) {
        *r = *r & 0x10000;
    }
    {
    volatile int *a = HW(0x10008030);
    volatile int *b = HW(0x10008020);
    volatile int *c = HW(0x10008000);
    *(char * volatile *)a = D_003A3D20;
    *b = 0;
    *c = 0x145;
    }
}
