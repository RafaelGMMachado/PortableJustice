#include "../include/common.h"
typedef struct Action {
    /* 0x00 */ s32 type;
    char pad04[0x68];
    /* 0x6C */ struct Action *next;
} Action;

typedef struct {
    /* 0x00 */ char *label;
    /* 0x04 */ Action *actions;
} Frame;

typedef struct {
    char pad00[0x50];
    /* 0x50 */ Frame *frames;
    char pad54[4];
    /* 0x58 */ u16 frame;
} Movie;

static inline void set(Action *p, Action *a) { p->next = a; }
void FUN_003352e0(Movie *self, Action *a)
{
    Frame *f;
    Action *p, *q;

    a->next = 0;
    f = (Frame *)(self->frame * sizeof(Frame) + (__SIZE_TYPE__)self->frames);
    p = f->actions;
    if (!p) {
        f->actions = a;
        return;
    }
    if (a->type == 4) {
        if (p->next) {
            do
                p = p->next;
            while (p->next);
            p->next = a;
            return;
        }
    store:
        /* asm vazio: impede o cross-jump de fundir este store com o do laço acima */
        asm("");
        p->next = a;
    } else {
        goto test;
        do {
            q = p->next;
            if (q->type == 4) {
                a->next = q;
                goto store;
            }
            p = q;
        test:;
            /* barreira na condição: o corpo relê p->next (senão o cse reaproveita o do teste) */
        } while (({ Action *n = p->next; asm("" : : : "memory"); n; }));
        goto store;
    }
}
