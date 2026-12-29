/* FUN_001964b0: retira o proximo item da fila circular (10 posicoes) e devolve uma copia; registra erro se vazia. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef int s32;

typedef struct Msg { u8 b[0x18]; } Msg;
typedef struct Queue { Msg item[10]; s32 head; s32 tail; s32 count; } Queue;

extern char D_003D2040[];
extern void FUN_00388a48(Msg *);
extern void handle_set(void *, void *);
extern void FUN_00388b38(Msg *, Msg *);
extern void debug_print(s32, char *, ...);
extern void FUN_00388a98(void *, Msg *);
extern void FUN_003889f8(Msg *, s32);

void *FUN_001964b0(void *ret, Queue *q)
{
    Msg m;

    FUN_00388a48(&m);
    handle_set(&m, 0);
    if (q->count > 0) {
        FUN_00388b38(&m, &q->item[q->head]);
        handle_set(&q->item[q->head], 0);
        q->head++;
        q->count--;
        if (q->head == 10)
            q->head = 0;
    } else {
        debug_print(0x40000, D_003D2040);
    }
    FUN_00388a98(ret, &m);
    FUN_003889f8(&m, 2);
    return ret;
}
