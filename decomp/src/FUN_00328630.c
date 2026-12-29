#include "../include/function_names.h"
#include "../include/common.h"

struct N {
    void *obj;
    u16 depth;              /* 0x04 */
    s64 color;              /* 0x08 */
    u16 ratio;              /* 0x10 */
    int a14;
    int a18;
    struct N *prev;         /* 0x1C */
    struct N *next;         /* 0x20 */
};
struct Pool { char pad[4]; int *f4; char pad2[0x14]; int f1C; };
struct L { struct N *head; struct Pool pool; };

extern struct N *FUN_0017cbf8(struct Pool *p);
extern void FUN_0017cc70(struct Pool *p, struct N *n);
extern void debug_print(int level, const char *fmt, ...);
extern char D_003ECD38[];
extern char D_003ECD68[];

void FUN_00328630(struct L *l, void *obj, u16 depth, int a14, int a18, s64 color, u16 ratio)
{
    struct N *n = FUN_0017cbf8(&l->pool);
    struct N *p;
    struct N *prev;

    if (!n) {
        return;
    }
    n->depth = depth;
    n->color = color;
    n->a14 = a14;
    n->a18 = a18;
    n->obj = obj;
    n->ratio = ratio;
    n->next = 0;
    n->prev = 0;
    if (!l->head) {
        l->head = n;
        return;
    }
    if (!obj || !a14 || !a18) {
        for (p = l->head; p; p = p->next) {
            if (p->depth == n->depth) {
                if (!obj) {
                    n->obj = p->obj;
                    if (!p->obj) {
                        debug_print(0x40000, D_003ECD38);
                        continue;
                    }
                }
                if (!a14) {
                    n->a14 = p->a14;
                }
                if (!a18) {
                    n->a18 = p->a18;
                }
                if (!ratio) {
                    n->ratio = p->ratio;
                }
                break;
            }
        }
    }
    if (!n->obj) {
        debug_print(0x40000, D_003ECD68, n->depth);
        FUN_0017cc70(&l->pool, n);
        return;
    }
    prev = 0;
    for (p = l->head; p; prev = p, p = p->next) {
        if (p->depth == n->depth) {
            if (prev) {
                struct N *next = p->next;

                prev->next = next;
                if (next) {
                    next->prev = prev;
                }
                FUN_0017cc70(&l->pool, p);
                p = prev->next;
            } else {
                struct N *next = p->next;

                l->head = next;
                if (next) {
                    next->prev = 0;
                }
                FUN_0017cc70(&l->pool, p);
                p = l->head;
            }
            if (!p || p->depth > n->depth) {
                break;
            }
        } else if (p->depth > n->depth) {
            break;
        }
    }
    if (!prev) {
        n->next = l->head;
        if (l->head) {
            l->head->prev = n;
        }
        l->head = n;
    } else {
        struct N *next = prev->next;

        n->prev = prev;
        n->next = next;
        if (next) {
            next->prev = n;
        }
        prev->next = n;
    }
}
