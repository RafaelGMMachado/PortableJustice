#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
typedef struct No { struct No *prox; int pad[2]; void *obj; } No;
typedef struct Self { char pad[0x68]; No *lista; } Self;
s64 actor_get_flags(void *);
void FUN_00135668(void *);
void FUN_00174ae0(No *);

int FUN_002a0968(Self *self) {
    No *prox = self->lista;
    int n = 0;
    while (prox != 0) {
        No *no = prox;
        prox = prox->prox;
        if (actor_get_flags(no->obj) & 0x800000) {
            FUN_00135668(no->obj);
            FUN_00174ae0(no);
        } else {
            n++;
        }
    }
    return n;
}
