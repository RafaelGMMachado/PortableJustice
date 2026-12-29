#include "../include/common.h"

typedef struct Edge {
    char pad0[0x44];
    struct Edge *next;
} Edge;

Edge *FUN_00330a78(Edge *e) {
    Edge *prev = 0;

    while (e != 0) {
        Edge *cur = e;

        e = e->next;
        cur->next = prev;
        prev = cur;
    }
    return prev;
}
