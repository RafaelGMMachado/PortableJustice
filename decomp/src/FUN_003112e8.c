/* Destrutor do g++ 2.95 (hipótese): apaga os 12 itens de +0x4C, libera os handles e, com o bit 0 de
 * flags, libera o objeto. */
#include "../include/function_names.h"
typedef short s16;
typedef int s32;

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *self, s32 flags); } VEnt;
typedef struct Item { const VEnt *vtbl; } Item;
typedef struct Obj {
    char p0[0x30];
    s32 h30;
    s32 h34;
    char p38[0x14];
    Item *item[12];  /* 0x4C */
    s32 h7C;
    s32 h80;
    s32 h84;
    char p88[0x24];
    s32 hAC;
    s32 hB0;
    char pB4[0x18];
    s32 hCC;
    s32 hD0;
} Obj;

extern void list_free_all(void *h);
extern void FUN_0017c7e8(void *p);

void FUN_003112e8(Obj *self, s32 flags)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        Item *p = self->item[i];
        if (p != 0) {
            p->vtbl[21].fn((char *)p + p->vtbl[21].delta, 3);
            self->item[i] = 0;
        }
    }
    list_free_all(&self->hD0);
    list_free_all(&self->hCC);
    list_free_all(&self->hB0);
    list_free_all(&self->hAC);
    list_free_all(&self->h84);
    list_free_all(&self->h80);
    list_free_all(&self->h7C);
    list_free_all(&self->h34);
    list_free_all(&self->h30);
    if (flags & 1) {
        FUN_0017c7e8(self);
    }
}
