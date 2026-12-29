#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct { f32 x, y, z; } V3;
typedef struct Node { struct Node *next; struct Node **pprev; } Node;
struct Link { s32 a, b; Node *node; };
struct Obj { struct VEnt *vt; char pad[0x24]; struct Link *f28; };
typedef V3 *(*Fn0)(void *);
extern s64 actor_get_flags(void *);
extern Node *D_005CE970[][120];
extern Node *D_005DCA70[][120];
extern Node *D_003FAF60;

/* Tira o objeto da lista da célula atual e põe na da célula onde ele está agora. */
void FUN_00182558(struct Obj *self)
{
    if (self && self->f28) {
        struct VEnt *e;
        char *th;
        s32 x, y;
        Node **dst;
        Node *n = self->f28->node;
        *n->pprev = n->next;
        if (n->next)
            n->next->pprev = n->pprev;
        e = self->vt;
        th = (char *)self + e[1].delta;
        x = ((s32)((V3 *)((Fn0)e[1].fn)(th))->x + 0x3C00) >> 8;
        e = self->vt;
        th = (char *)self + e[1].delta;
        y = ((s32)((V3 *)((Fn0)e[1].fn)(th))->y + 0x3C00) >> 8;
        if (x >= 0 && x < 0x78 && y >= 0 && y < 0x78) {
            if (actor_get_flags(self) & 0x8000)
                dst = &D_005DCA70[y][x];
            else
                dst = &D_005CE970[y][x];
        } else {
            dst = &D_003FAF60;
        }
        n->next = *dst;
        n->pprev = dst;
        *dst = n;
        if (n->next)
            n->next->pprev = &n->next;
    }
}
