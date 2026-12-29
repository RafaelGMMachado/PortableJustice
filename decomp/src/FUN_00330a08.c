#include "../include/common.h"

typedef struct Edge {
    char pad00[0x44];
    /* 0x44 */ struct Edge *next;
} Edge;

extern s32 FUN_003307a8(Edge *a, Edge *b, Edge *e);

s32 FUN_00330a08(Edge *a, Edge *b, Edge *e)
{
    while (e) {
        if (FUN_003307a8(a, b, e) == 1)
            return 0;
        e = e->next;
    }
    return 1;
}
