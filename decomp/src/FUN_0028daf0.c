/* FUN_0028daf0: golpe em area: acerta o alvo e depois todos os que estao no raio em volta do dono.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Stats {
    char pad0[8];
    f32 dmg;        /* 0x08 */
} Stats;

typedef struct Self {
    s32 f0;
    Stats *stats;   /* 0x04 */
    u32 flags;      /* 0x08 */
    char padC[8];
    f32 radius;     /* 0x14 */
} Self;

typedef struct Node {
    struct Node *next;
    s32 f4;
    s32 f8;
    Obj *obj;       /* 0x0C */
} Node;

typedef struct List {
    Node *head;
    s32 pad[3];
} List;

extern char D_003E46C8[];
extern void handle_set(void *, void *);
extern void *handle_target(void *);
extern void list_free_all(void *);
extern s32 FUN_001acb98(void *, void *);
extern void FUN_001acd30(Obj *, void *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_001ad6f8(void *, s32, s32, void *, void *, u32, f32);
extern void FUN_00163408(f32, f32, Obj *, Obj *, s32, s32, s32, s32, s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00322348(V3 *, f32, s16, f32, f32, TargetMask, List *, void *, s32, s32, s32);

static inline void *vptr(Obj *o, s32 slot)
{
    VEnt *e = &o->vt[slot];

    return e->fn((char *)o + e->d);
}

void ExplodingArrowEffect_v6(Self *self, Obj *owner, Obj *target, s32 a3, s32 t0)
{
    List list;
    V3 pos;
    s64 mask;
    void *p;
    s32 fl;
    Node *n;

    fl = 0x8000000;
    list.head = 0;
    handle_set(&list, handle_target((char *)owner + 0x5C));
    p = handle_target(&list);
    list_free_all(&list);
    if (FUN_001acb98(p, D_003E46C8))
        fl = 0x8000100;
    if (self->flags & 0x100)
        fl |= 0x800;
    {
        void *a = vptr(target, 1);
        void *b = vptr(target, 11);
        void *c = vptr(target, 13);

        FUN_001ad6f8(a, 6, 1, b, c, 0, 10.0f);
    }
    FUN_00163408(self->stats->dmg, self->stats->dmg, target, owner, fl, 0, a3, t0, 0);
    FUN_001acd30(target, p, D_003E46C8);
    mask = (((s64)0xB000 << 20) | 0x8080) << 2;
    list.head = 0;
    FUN_00181bb8(&mask);
    pos = *(V3 *)vptr(owner, 1);
    FUN_00322348(&pos, self->radius, 0, -1.0f, 0.0f, 0, &list, 0, 0, 0, 0);
    FUN_00181bd0();
    for (n = list.head; n; n = n->next) {
        Obj *o = n->obj;

        if (o != target && o != owner && !(actor_get_flags(o) & ((s64)0x8000 << 20))) {
            s32 k;

            fl = 0x8000000;
            k = FUN_001acb98(p, D_003E46C8) ? 0x8000100 : fl;
            FUN_00163408(self->stats->dmg, self->stats->dmg, o, owner, k, 0, a3, t0, 0);
            FUN_001acd30(o, p, D_003E46C8);
        }
    }
    list_free_all(&list);
}
