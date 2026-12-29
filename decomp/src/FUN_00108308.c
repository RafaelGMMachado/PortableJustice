#include "../include/common.h"

typedef struct { s32 w[0x3C0]; } Block;

typedef struct Node {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[8];
    void *owner;
    u8 pad18[4];
    Block data;
} Node;

typedef struct Slot {
    s32 f0;
    Node *node;
    u8 pad8[0x14];
    u16 flags;
    u8 pad1E[2];
} Slot;

typedef struct { s32 f0; u8 f4; s8 count; u8 pad6[2]; s32 pad8[8]; } Head;

typedef struct Anim {
    s32 f0;
    u8 f4;
    s8 count;
    u8 pad6[2];
    Slot slot[1];
} Anim;

extern Node *FUN_00105050(void);

static inline void slot_init(Slot *s)
{
    s->f0 = 0;
    s->node = 0;
    s->flags = 0;
}

/* Construtor de copia: cabecalho e, para cada faixa ativa, um no novo com o bloco de 0xF00 bytes (nomes sao hipoteses). */
Anim *FUN_00108308(Anim *self, Anim *src)
{
    s32 i;

    {
        Slot *s = self->slot;
        s32 j;

        for (j = 0; j != -1; j--) {
            slot_init(s);
            s++;
        }
    }
    *(Head *)self = *(Head *)src;
    self->f0 = 0;
    for (i = 0; i < self->count; i++) {
        if (!(self->slot[i].flags & 0x4800)) {
            self->slot[i].node = 0;
        } else {
            self->slot[i].node = FUN_00105050();
            self->slot[i].node->owner = &self->slot[i];
            self->slot[i].node->f8 = src->slot[i].node->f8;
            self->slot[i].node->f0 = src->slot[i].node->f0;
            self->slot[i].node->f4 = src->slot[i].node->f4;
            self->slot[i].node->data = src->slot[i].node->data;
        }
    }
    return self;
}
