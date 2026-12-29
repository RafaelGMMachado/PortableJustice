#include "../include/common.h"

typedef struct {
    /* 0x00 */ s32 solid;
    /* 0x04 */ s32 fill0;
    /* 0x08 */ s32 fill1;
    /* 0x0C */ void *edges;
} Path;

extern s32 FUN_003306e0(void *poly);
extern void *FUN_00330a78(void *edges);

void FUN_0033c468(void *shape, Path *p)
{
    if (FUN_003306e0(p->edges)) {
        if (p->fill0 > 0 && p->fill1 == 0) {
            p->solid = 1;
            p->edges = FUN_00330a78(p->edges);
        } else {
            p->solid = 0;
        }
    } else {
        if (p->fill0 == 0 && p->fill1 > 0) {
            p->solid = 1;
        } else {
            p->solid = 0;
            p->edges = FUN_00330a78(p->edges);
        }
    }
}
