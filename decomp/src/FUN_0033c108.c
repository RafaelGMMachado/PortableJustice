#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Edge {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    char pad08[8];
    /* 0x10 */ u64 color;
    /* 0x18 */ u64 lineColor;
    /* 0x20 */ u8 flags;
    /* 0x24 */ s32 fill0;
    /* 0x28 */ s32 fill1;
    /* 0x30 */ u64 color0;
    /* 0x38 */ u64 color1;
    /* 0x40 */ struct Edge *prev;
    /* 0x44 */ struct Edge *next;
} Edge;

typedef struct Path {
    /* 0x00 */ s32 solid;
    /* 0x04 */ s32 fill0;
    /* 0x08 */ s32 fill1;
    /* 0x0C */ Edge *first;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 done;
    /* 0x28 */ struct Path *next;
} Path;

typedef struct {
    char pad00[0x34];
    /* 0x34 */ Path *paths;
    /* 0x38 */ Path *closed;
} Contour;

extern void *FUN_0017c778(s32 size);
extern void FUN_0017c7e8(void *p);
extern f32 FUN_003401a8(Edge *a, Edge *b);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003EF120[];
extern const char D_003EF150[];

/* Separa os caminhos por cor de preenchimento: um contorno novo para cada estilo usado. */
void FUN_0033c108(void *shape, Contour *self)
{
    Path *p, *np, *q, *pn;
    Edge *e, *ne, *last, *r;
    u16 max, i;
    u64 color;
    s32 found, n, dup;

    for (p = self->paths; p; p = p->next) {
        max = 0;
        for (e = p->first; e; e = e->next) {
            if (e->fill0 > max)
                max = e->fill0;
            if (e->fill1 > max)
                max = e->fill1;
        }
        for (i = 1; i <= max; i++) {
            found = 0;
            color = 0;
            np = 0;
            for (e = p->first; e; e = e->next) {
                if (e->fill0 == i || e->fill1 == i) {
                    np = FUN_0017c778(sizeof(Path));
                    if (!np) {
                        debug_print(0x40000, D_003EF120);
                        return;
                    }
                    np->solid = 0;
                    np->fill0 = 0;
                    np->fill1 = 0;
                    np->first = 0;
                    np->count = 0;
                    np->unk14 = 0;
                    np->unk18 = 0;
                    np->unk1C = 0;
                    np->unk20 = 0;
                    np->done = 0;
                    np->next = 0;
                    found = 1;
                    break;
                }
            }
            n = 0;
            last = 0;
            if (found) {
                for (e = p->first; e; e = e->next) {
                    if (e->fill0 == i || e->fill1 == i) {
                        dup = 0;
                        for (ne = np->first; ne; ne = ne->next) {
                            if (FUN_003401a8(ne, e) < 0.25f) {
                                dup = 1;
                                break;
                            }
                        }
                        if (!dup) {
                            if (e->fill0 == i)
                                color = e->color0;
                            else if (e->fill1 == i)
                                color = e->color1;
                            r = FUN_0017c778(sizeof(Edge));
                            if (r) {
                                r->x = e->x;
                                r->y = e->y;
                                r->fill0 = e->fill0;
                                r->fill1 = e->fill1;
                                r->color = color;
                                r->lineColor = e->lineColor;
                                r->flags = e->flags;
                                                                r->prev = last;
                            r->next = 0;
                                if (!np->first) {
                                    np->first = r;
#ifndef __mips__
                                    if (!e->next) { /* no console, o ponteiro nulo aponta para zeros */
                                        np->fill0 = np->fill1 = 0;
                                    } else
#endif
                                    {
                                    np->fill0 = e->next->fill0;
                                    np->fill1 = e->next->fill1;
                                    }
                                } else {
                                    last->next = r;
                                }
                                last = r;
                                n++;
                            } else {
                                debug_print(0x40000, D_003EF150);
                                return;
                            }
                        }
                    }
                }
                np->count = n;
                if (!self->closed) {
                    self->closed = np;
                } else {
                    q = self->closed;
                    while (q->next)
                        q = q->next;
                    np->next = 0;
                    q->next = np;
                }
            }
        }
    }
    pn = self->paths;
    while (pn) {
        np = pn;
        pn = pn->next;
        e = np->first;
        while (e) {
            Edge *d = e;

            e = e->next;
            FUN_0017c7e8(d);
        }
        np->first = 0;
        FUN_0017c7e8(np);
    }
    self->paths = 0;
}
