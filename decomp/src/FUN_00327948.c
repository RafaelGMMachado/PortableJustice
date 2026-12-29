#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node {
    char pad00[0x28];
    /* 0x28 */ void *color;
    /* 0x2C */ struct Node *next;
} Node;

typedef struct Group {
    /* 0x00 */ s32 key;
    /* 0x04 */ Node *actions;
    /* 0x08 */ struct Group *next;
} Group;

typedef struct {
    char pad00[0x38];
    /* 0x38 */ Node *records;
    /* 0x3C */ Node *actions;
    /* 0x40 */ Group *groups;
} Button;

extern void FUN_00326988(Node *n, s32 flags);
extern void FUN_0017c7e8(void *p);

void FButton_v31(Button *self)
{
    if (self->actions) {
        Node *n, *p;

        n = self->actions;
        while (n) {
            p = n;
            asm("" : "=r"(p) : "0"(p));
            n = p->next;
            if (p)
                FUN_00326988(p, 3);
        }
        self->actions = 0;
    }
    if (self->records) {
        Node *n, *p;

        n = self->records;
        while (n) {
            p = n;
            asm("" : "=r"(p) : "0"(p));
            n = p->next;
            if (p->color) {
                FUN_0017c7e8(p->color);
                p->color = 0;
            }
            FUN_0017c7e8(p);
        }
        self->records = 0;
    }
    if (self->groups) {
        Group *g, *q;

        g = self->groups;
        while (g) {
            Node *n, *p;

            q = g;
            asm("" : "=r"(q) : "0"(q));
            g = q->next;
            n = q->actions;
            while (n) {
                p = n;
                asm("" : "=r"(p) : "0"(p));
                n = p->next;
                if (p)
                    FUN_00326988(p, 3);
            }
            FUN_0017c7e8(q);
        }
        self->groups = 0;
    }
}
