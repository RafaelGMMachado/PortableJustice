#include "../include/common.h"

typedef struct Grid {
    char p[0x39C];
    char *rows;   /* 0x39C */
    char q[8];
    s32 stride;   /* 0x3A8 */
    s32 count;    /* 0x3AC */
} Grid;

void FUN_0031b838(void *self, char *a, char *b, char *c);

void FUN_0031b750(Grid *g)
{
    u32 i = 1;
    char *prev;
    char *cur;
    char *next;

    cur = g->rows;
    prev = cur;
    next = cur + g->stride * 0x30;
    FUN_0031b838(g, cur, cur, next);
    {
        s32 d = g->stride * 0x30;
        cur += d;
        next += d;
    }
    if (i < (u32)(g->count - 1)) {
        do {
            FUN_0031b838(g, prev, cur, next);
            i++;
            {
                s32 d = g->stride * 0x30;
                prev += d;
                cur += d;
                next += d;
            }
        } while (i < (u32)(g->count - 1));
    }
    FUN_0031b838(g, prev, cur, cur);
}
