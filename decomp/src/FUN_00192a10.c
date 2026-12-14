typedef struct N { char p[0x1C]; struct N *next; } N;
typedef struct H { char p[0x24]; N *a24; N *a28; } H;
extern char D_00667880[];
extern void FUN_0017d3c8(char *);
extern void FUN_0017cc70(char *, N *);
extern void FUN_0017d318(char *);

void FUN_00192a10(H *o)
{
    N *n;
    N *t;
    N *h;
    FUN_0017d3c8(D_00667880);
    h = o->a24;
    if (h) {
        n = h;
        do {
            t = n;
            n = n->next;
            FUN_0017cc70(D_00667880, t);
        } while (n);
        o->a24 = 0;
    }
    h = o->a28;
    if (h) {
        n = h;
        do {
            t = n;
            n = n->next;
            FUN_0017cc70(D_00667880, t);
        } while (n);
        o->a28 = 0;
    }
    FUN_0017d318(D_00667880);
}
