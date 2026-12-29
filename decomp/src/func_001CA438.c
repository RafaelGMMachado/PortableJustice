/* func_001CA438: avisa cada objeto da lista (metodo virtual 4) com a posicao e o id do dono. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, V3 *, s16); } VEnt;
typedef struct Obj { char pad0[0x2C]; VEnt *vt; } Obj;
typedef struct Node { struct Node *next; char pad4[8]; Obj *obj; } Node;
typedef struct Iter { s32 a; Node *cur; s32 c[6]; } Iter;
typedef struct Owner { s32 a; s16 id; char pad6[0x81E]; Node *head; } Owner;

#ifdef __mips__
extern void FUN_00174ce0(Iter *, void *, s32);
#else
extern void FUN_00174ce0(Iter *, void *, long long);
#endif
extern void FUN_00174dc8(Iter *);
extern void FUN_00174d78(Iter *, s32);

void Player_v59(Owner *self, V3 *pos) {
    V3 p = *pos;
    V3 *pp = &p;
    V3 unused; /* vaga de 16 bytes sem uso no quadro original (sp+0x10) */
    Iter it;
    Node *n;

    FUN_00174ce0(&it, &self->head, 0);
    for (n = it.cur; n; n = it.cur) {
        Obj *o = n->obj;

        o->vt[4].fn((char *)o + o->vt[4].delta, pp, self->id);
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
}
