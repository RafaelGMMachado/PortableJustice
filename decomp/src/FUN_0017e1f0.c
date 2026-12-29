#include "../include/function_names.h"
typedef struct Xf { float m[12]; } Xf;
extern void lib_memset(Xf *, int, int);
extern void FUN_00107ef8(void *, int, Xf *);
extern void FUN_00140fb0(Xf *);
extern void FUN_00142640(void *, Xf *, void *);
extern void FUN_001427d0(void *, Xf *, void *);

void FUN_0017e1f0(char *o, void *p, int idx, void *q, void *r)
{
    Xf x;
    char *base;
    lib_memset(&x, 0, 0x30);
    base = o + *(unsigned short *)(o + 0x5C) * 16;
    if (p != 0) {
        FUN_00107ef8(p, *(int *)(base + idx * 0x34), &x);
    } else {
        FUN_00140fb0(&x);
    }
    base = base + idx * 0x34;
    if (q != 0) {
        FUN_00142640(q, &x, base + 0x28);
    }
    if (r != 0) {
        FUN_001427d0(r, &x, base + 0x10);
    }
}
