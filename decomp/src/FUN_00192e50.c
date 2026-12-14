/* Atualizacao do agente: recalcula o no atual do caminho; sem no, libera a lista e devolve 0.
 * Se a distancia (Manhattan, em celulas da grade) ate o no passar de metade do limite e nao
 * houver bloqueio, replaneja e devolve 2; caso contrario devolve 1. */
asm(".extern D_003F7EBC, 4");

typedef struct Node00192e50 {
    char pad0[0x10];
    int index;
    char pad14[0x1C - 0x14];
    struct Node00192e50 *next;
} Node00192e50;

typedef struct Point00192e50 {
    int x;
    int y;
} Point00192e50;

typedef struct Agent00192e50 {
    char pad0[8];
    Point00192e50 cell;
    char pad10[0x20 - 0x10];
    int blocked;
    int f24;
    Node00192e50 *list;
    Node00192e50 *current;
} Agent00192e50;

typedef struct Grid00192e50 {
    char pad0[0x30];
    int width;
} Grid00192e50;

extern Node00192e50 *FUN_00192f40(Agent00192e50 *self);
extern void FUN_00192f70(Agent00192e50 *self, Node00192e50 *node);
extern void FUN_0017cc70(void *pool, Node00192e50 *node);
extern char D_00667880[];
extern Grid00192e50 *D_003F7368;
extern int D_003F7EBC;

static inline int Grid_Distance(Grid00192e50 *grid, int index, Point00192e50 *from)
{
    int x;
    int y;

    /* sem codigo gerado; fixa a ordem de alocacao do compilador original */
    asm("");
    x = index % grid->width;
    y = index / grid->width;
    return __builtin_abs(x - from->x) + __builtin_abs(y - from->y);
}

static inline void FreeList(Agent00192e50 *self)
{
    Node00192e50 *p;
    Node00192e50 *dead;

    if (self->list) {
        p = self->list;
        do {
            dead = p;
            p = p->next;
            FUN_0017cc70(D_00667880, dead);
        } while (p);
        self->list = 0;
    }
}

int FUN_00192e50(Agent00192e50 *self)
{
    Node00192e50 *node;

    node = FUN_00192f40(self);
    self->current = node;
    if (!node) {
        self->current = 0;
        FreeList(self);
        return 0;
    }
    if (Grid_Distance(D_003F7368, node->index, &self->cell) > D_003F7EBC / 2) {
        if (self->blocked == 0) {
            FUN_00192f70(self, node);
            return 2;
        }
    }
    return 1;
}
