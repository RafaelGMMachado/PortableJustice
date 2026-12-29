#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
typedef struct No { struct No *prox; int pad[2]; void *obj; } No;
typedef struct Self { char pad[0x10C]; No *lista; } Self;
s64 actor_get_flags(void *);
void FUN_00174ae0(No *);

int FUN_002ff720(Self *self) {
    No *prox = self->lista;
    int n = 0;
    while (prox != 0) {
        No *no = prox;
        prox = prox->prox;
        if (no->obj == 0 || (actor_get_flags(no->obj) & 0x800000)) {
            FUN_00174ae0(no);
        } else {
            n++;
        }
    }
    return n;
}
