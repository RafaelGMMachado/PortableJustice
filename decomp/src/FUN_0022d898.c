/* FUN_0022d898 (BarrierWall): recebe dano: desconta da vida e solta as faiscas contra quem bateu.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj Obj;
typedef struct Node { char p00[0xC]; Obj *obj; } Node;
typedef struct Handle { Node *p; } Handle;

typedef struct Damage {
    s32 f00;
    Handle from;            /* 0x04 */
    f32 amount;             /* 0x08 */
} Damage;

typedef struct Wall {
    char p00[0x70];
    f32 health;             /* 0x70 */
} Wall;

extern void FUN_0022d208(Wall *, Obj *);
extern void *handle_target(Handle *);

static inline s32 h_null(Handle *h)
{
    s32 r = 0;

    if (h->p == 0 || h->p->obj == 0)
        r = 1;
    return r;
}

void BarrierWall_v30(Wall *self, Damage *d)
{
    f32 a = d->amount;

    self->health -= a;
    if (!h_null(&d->from))
        FUN_0022d208(self, handle_target(&d->from));
}
