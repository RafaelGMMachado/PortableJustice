#include "../include/function_names.h"
asm(".extern D_003F71DC, 4");
typedef struct N { int id; int flags; struct P *p; struct N *next; } N;
typedef struct P { int pad0; unsigned short lvl; char pad1[0x16]; int gen; N *slot[8]; } P;
extern int D_003F71DC;
extern int D_003F8464;
extern int D_003FAA04;
extern int D_003F7370;
extern char D_004C2280[];
extern char D_004D2280[];

/* Os 2 nops completam o laco curto: o rotulo de entrada no meio dele impede a ferramenta de inseri-los. */
static inline int busy(N *q)
{
    int f = q->flags & 2;
#ifdef __mips__
    asm(".set noreorder\n\tnop\n\tnop\n\t.set reorder" : "=r"(f) : "0"(f));
#endif
    return f;
}

N *dma_list_add(int id, int k, P *p, N *prev, int fl)
{
    N *n;
    N *q;
    int c = D_003FAA04;
    if (c >= 0x800) return 0;
    n = (N *)(D_003F71DC * 0x8000 + D_004C2280 + c * 16);
    D_003FAA04 = c + 1;
    if (p != 0) {
        if (p->lvl >= D_003F8464) p = 0;
    }
    n->flags = fl;
    n->p = p;
    n->id = id & 0x0FFFFFFF;
    if (p != 0) {
        q = 0;
        if (p->gen == D_003F7370) {
            q = p->slot[k];
        } else {
            int i = 0;
            do {
                p->slot[i] = 0;
                i++;
            } while (i < 8);
            p->gen = D_003F7370;
        }
        p->slot[k] = n;
    } else {
        q = 0;
    }
    if (prev != 0) {
        if (prev->flags & 2) {
            n->flags |= 2;
        } else {
            prev->flags |= 2;
        }
        n->next = prev->next;
        prev->next = n;
        return n;
    }
    if (q != 0 && (fl ^ 1) & 1) {
        while (busy(q)) q = q->next;
        n->next = q->next;
        q->next = n;
        return n;
    }
    {
        N *h = *(N **)(D_003F71DC * 32 + k * 4 + D_004D2280);
        n->next = h->next;
        h->next = n;
    }
    return n;
}
