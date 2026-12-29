#include "../include/function_names.h"
typedef struct Obj {
    char pad0[0x30];
    void *f30;
} Obj;

/* a1 e a2 vão junto (já estão nos registradores, não geram código) e decidem a alocação s1/s2. */
#ifdef __mips__
extern void FUN_0032a688(void *, int, int);
#else
/* A chamada omite o quarto argumento: no console é o a3 desta função. */
extern void FUN_0032a688(void *, int, int, int);
#define FUN_0032a688(self, next, m) FUN_0032a688(self, next, m, a3)
#endif
extern void FUN_00332828(void *, int, int);
extern void FUN_0032a710(void *, int, int);

void FSprite_v24(Obj *self, int a1, int a2, int a3)
{
    char pad[16]; /* local sem uso: o original reserva 16 bytes de pilha */

    FUN_0032a688(self->f30, a1, a2);
    FUN_00332828(self->f30, a2, a3);
    FUN_0032a710(self->f30, a2, a3);
}
