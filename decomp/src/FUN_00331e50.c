/* FUN_00331e50: troca o texto de todos os itens com o nome dado (string de 8 bits). O teste do nome nulo le name[0] como no original (la o endereco 0 e legivel). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s16 delta;
    s16 index;
    const char *(*fn)(void *);
} VEnt;

typedef struct Item {
    char pad0[0x2C];
    VEnt *vtbl;    /* 0x2C */
    char pad30[0x88 - 0x30];
    s64 color;     /* 0x88 */
} Item;

typedef struct Node {
    Item *item;
    struct Node *next;
} Node;

typedef struct {
    char pad0[0xC4];
    Node *items;   /* 0xC4 */
} Movie;

extern void FUN_0033e188(Item *o, const char *str, s32 keep);
extern s32 lib_strcasecmp(const char *a, const char *b);

static inline const char *get_name(Item *o)
{
    return o->vtbl[20].fn((char *)o + o->vtbl[20].delta);
}

void FUN_00331e50(Movie *self, const char *name, const char *text)
{
    Node *n;

    if (!name && !*name) {
        return;
    }
    for (n = self->items; n; n = n->next) {
        const char *s = get_name(n->item);

        if (s && lib_strcasecmp(s, name) == 0) {
            FUN_0033e188(n->item, text, 0);
        }
    }
}
