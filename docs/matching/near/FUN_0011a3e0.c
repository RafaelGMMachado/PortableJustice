asm(".extern D_003F71DC, 4");
typedef struct N { int id; int flags; struct P *p; struct N *next; } N;
typedef struct P { int pad0; unsigned short lvl; char pad1[0x16]; int gen; N *slot[8]; } P;
extern int D_003F71DC;
extern int D_003F8464;
extern int D_003FAA04;
extern int D_003F7370;
extern char D_004C2280[];
extern char D_004D2280[];

N *FUN_0011a3e0(int id, int k, P *p, N *prev, int fl)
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
        while (q->flags & 2) q = q->next;
        n->next = q->next;
        q->next = n;
        return n;
    }
    q = *(N **)(k * 4 + D_003F71DC * 32 + D_004D2280);
    n->next = q->next;
    q->next = n;
    return n;
}
