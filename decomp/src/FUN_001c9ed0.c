/* FUN_001c9ed0: monta a lista de alvos do personagem: objetos perto dele, sem os ignorados pelas flags.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct { s16 d; s16 pad; void *(*f)(void *); } VEnt;
typedef struct { f32 x, y, z; } V3;
typedef struct Node Node;
typedef struct { Node *head; } __attribute__((aligned(16))) List;
typedef struct Actor {
    VEnt *vt;
    s16 cell;
    char pad6[0x20 - 6];
    char link[0x1B4 - 0x20];
    struct { Node *head; } targets;
} Actor;
struct Node { char p0[0xC]; Actor *elem; };
typedef struct { s32 w0; Node *node; s32 pad[6]; } Iter;

extern void list_free_all(void *);
extern void FUN_00174ce0(Iter *, List *, s64);
extern void FUN_00174dc8(Iter *);
extern void FUN_00174d78(Iter *, s32);
extern void FUN_00174bc8(void *, void *, Actor *);
extern s64 actor_get_flags(Actor *);
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
extern f32 sqrtf(f32);

static inline V3 *pos(Actor *o) { return (V3 *)o->vt[1].f((char *)o + o->vt[1].d); }
static inline f32 radius(Actor *o) { return ((f32 (*)(void *))o->vt[5].f)((char *)o + o->vt[5].d); }
static inline f32 height(Actor *o) { return ((f32 (*)(void *))o->vt[7].f)((char *)o + o->vt[7].d); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline f32 v3_len(V3 *a) { return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z); }

void FUN_001c9ed0(Actor *self, s32 above, TargetMask filter, s32 only, f32 unused, f32 range, f32 h)
{
    List near;
    Actor *found[256];
    V3 p;
    Iter it;
    V3 d;
    Node *node;
    s32 n = 0;
    s32 i;

    near.head = 0;
    if (h < 0.01f) h = 120.0f;
    list_free_all(&self->targets);
    p = *pos(self);
    p.z += height(self) * 0.75f;
    FUN_00322300(&p, self->cell, filter, &near, 0, 1, range, h, 0.0f);
    FUN_00174ce0(&it, &near, 0);
    for (node = it.node; node; FUN_00174dc8(&it), node = it.node) {
        Actor *o = node->elem;
        if (o && o != self && !(actor_get_flags(o) & (((s64)0x20009 << 20) | 0x200))
            && (!only || (actor_get_flags(o) & ((s64)0x8000 << 16)))) {
            f32 dx = pos(o)->x - pos(self)->x;
            f32 dy = pos(o)->y - pos(self)->y;
            v3_set(&d, dx, dy, 0.0f);
            if (!(range <= v3_len(&d) - radius(o))) {
                if (!above || !(pos(o)->z + height(o) < pos(self)->z - 24.0f)) found[n++] = o;
            }
        }
    }
    FUN_00174d78(&it, 2);
    for (i = n - 1; i >= 0; i--) FUN_00174bc8(&self->targets, found[i]->link, found[i]);
    list_free_all(&near);
}
