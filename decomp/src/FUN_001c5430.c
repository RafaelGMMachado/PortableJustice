#include "../include/common.h"

struct E { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; s32 g; s32 h; };

struct T {
    char p[0xAD];
    s8 n;
    char p2[10];
    struct E e[0x30];   /* 0xB8 */
};

void FUN_001c5430(struct T *t, s32 flag)
{
    s32 i = flag != 0;

    for (; i < t->n; i++) {
        t->e[i].a = 0;
        t->e[i].c = 0;
    }
    *(s32 *)((char *)t + 0x37C) = 0;
}
