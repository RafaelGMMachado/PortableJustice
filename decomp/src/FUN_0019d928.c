#include "../include/function_names.h"
struct Tbl { int slot[32]; char data[0x2100 - 0x80]; int tail; };
extern char D_003D2B50[];
extern char D_003F7F40[];
extern void debug_print(int a, char *b);
extern void FUN_0019c7b8(void *p, int a, char *b);

void FUN_0019d928(struct Tbl *t)
{
    int i = 0;
    int *s;
    debug_print(4, D_003D2B50);
    s = t->slot;
    do {
        *s = 0;
        FUN_0019c7b8((char *)t + (i * 0x104 + 0x80), 0, D_003F7F40);
        i++;
        s++;
    } while (i < 0x20);
    t->tail = 0;
}
