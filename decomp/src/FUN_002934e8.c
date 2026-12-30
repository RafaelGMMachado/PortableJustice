/* Golpe em area: aplica dano ao alvo, procura quem esta no raio e atordoa os encontrados. Nomes
   sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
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
    char pad8[0xC];
    f32 stun;       /* 0x14 */
    f32 radius;     /* 0x18 */
} Self;

typedef struct Node {
    struct Node *next;
    s32 f4;
    s32 f8;
    void *obj;      /* 0x0C */
} Node;

typedef struct List {
    Node *head;
    s32 pad[3];
} List;

extern void FUN_001ad6f8(void *, s32, s32, void *, void *, u32, f32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3 *, f32, s16, f32, f32, s64, List *, void *, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s16, f32, f32, TargetMask, List *, void *, s32, s32, s32);
#endif
extern void FUN_0011f010(void *, s32);
extern void list_free_all(List *);

static inline void *vptr(Obj *o, s32 slot)
{
    VEnt *e = &o->vt[slot];

    return ((void *(*)(void *))e->fn)((char *)o + e->d);
}

void BullseyeEffect_v6(Self *self, void *by, Obj *tgt, f32 *amt, s32 *hit)
{
    List list;
    V3 pos;
    s64 mask;
    Node *n;

    {
        void *p = vptr(tgt, 1);
        void *a = vptr(tgt, 11);
        void *b = vptr(tgt, 13);

        FUN_001ad6f8(p, 6, 1, a, b, 0, 10.0f);
    }
    FUN_00163408(self->stats->dmg, self->stats->dmg, tgt, by, 0x8000020, 0, amt, hit, 0);
    mask = ((s64)0xB002 << 22) | 0x300;
    list.head = 0;
    FUN_00181bb8(&mask);
    pos = *(V3 *)vptr(tgt, 1);
    FUN_00322348(&pos, self->radius, 0, -1.0f, 0.0f, (s64)0x8000 << 21, &list, 0, 0, 0, 0);
    FUN_00181bd0();
    for (n = list.head; n; n = n->next) {
        FUN_0011f010(n->obj, self->stun * 60.0f);
    }
    *hit = 1;
    list_free_all(&list);
}
