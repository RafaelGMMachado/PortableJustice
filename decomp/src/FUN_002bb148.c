/* Escolhe o proximo ponto do caminho com nome a partir da posicao do alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct { struct VEnt *vt; } Obj;
typedef struct {
    u8 pad0[0x1C];
    s32 path;
    s32 node;
    u8 pad24[0x1C];
} Walker;
typedef struct {
    V3 pos;
    u8 pad0C[0x30];
    s32 index;
} Node;
typedef struct {
    u8 pad0[8];
    V3 goal;
    s32 found;
    u8 type;
    u8 pad19[7];
    char *name;
    s16 node;
} Self;

extern char D_003E6138[];
extern Walker *FUN_002bb130(Walker *);
extern void FUN_00167038(Walker *, char *, V3 *);
extern s32 FUN_00166820(char *);
extern void FUN_00167090(Walker *);
extern Node *FUN_00167208(s32, s32);
extern void debug_print(s32, const char *, ...);
extern f32 sqrtf(f32);

typedef V3 *(*PosFn)(void *);

void FUN_002bb148(Self *self, Obj *target)
{
    Walker w;
    V3 pos;
    Node *n;
    f32 dx, dy;

    if (self->name == 0)
        return;
    FUN_002bb130(&w);
    pos = *((PosFn)target->vt[1].fn)((char *)target + target->vt[1].delta);
    FUN_00167038(&w, self->name, &pos);
    w.path = FUN_00166820(self->name);
    if (w.path == -1) {
        debug_print(0x80000000, D_003E6138, self->name);
        self->found = 0;
        return;
    }
    if (self->node == -1) {
        FUN_00167090(&w);
        self->node = w.node;
    } else
        w.node = self->node;
    n = FUN_00167208(w.path, w.node);
    if (n == 0) {
        self->found = 0;
        return;
    }
    dx = pos.x - n->pos.x;
    dy = pos.y - n->pos.y;
    if (sqrtf(dx * dx + dy * dy) < 48.0f)
        n = FUN_00167208(w.path, w.node + 1);
    if (self->node > 0 && n->index == 0) {
        if (self->type != 64) {
            if (self->type == 65)
                self->node = 0;
        }
        return;
    }
    self->node = n->index;
    self->goal = n->pos;
    self->found = 1;
}
