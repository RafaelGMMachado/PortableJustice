#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct { f32 x, y, z; } V3;

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct {
    VEntry *vt;
} Obj;

typedef struct {
    s32 f0;
    s32 f4;
    VEntry *vt;
} Item;

typedef struct {
    char p0[8];
    VEntry *vt;
    char p1[8];
    s32 done;
    Obj *owner;
} Self;

typedef struct Node {
    struct Node *next;
    char p[8];
    Obj *obj;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    s32 count;
} List;

typedef void *(*GetFn)(void *);
typedef s32 (*FindFn)(void *, void *);
typedef s32 (*AddFn)(void *, Item *);
typedef void (*DtorFn)(void *, s32);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

extern void FUN_001e6168(Obj *, void *, char *, s32, s32, s32, s32, s32, f32);
extern void FUN_00181bb8(u64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3 *, void *, u64, List *, s32, s32, s32, s32, f32, f32, f32);
#else
extern void FUN_00322348(V3 *, f32, void *, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern void FUN_0030c530(Obj *);
extern u64 actor_get_flags(Obj *);
extern void FUN_0030c4c8(Obj *);
extern void *boss_EffectPersistantLightningBolt_type(void);
extern void *FUN_0017b380(s32);
extern Item *boss_EffectPersistantLightningBolt_construct(void *, Obj *, Obj *, f32);
extern void list_free_all(List *);

extern char D_006CDE88[];

static inline void *vcall_get(Obj *o, s32 off) {
    VEntry *e = VENT(o, off);
    return ((GetFn)e->f)((char *)o + e->d);
}

s32 boss_EffectSuperNova_v2(Self *self) {
    List list;
    V3 pos;
    u64 flags;
    Node *n;

    if (!self->done) {
        FUN_001e6168(self->owner, vcall_get(self->owner, 8), D_006CDE88, 0x14, 0, 0, 0xFFFE, 4, 400.0f);
        self->done = 1;
    }
    list.head = 0;
    flags = 0x2000820200ULL;
    FUN_00181bb8(&flags);
    pos = *(V3 *)vcall_get(self->owner, 8);
#ifdef __mips__
    FUN_00322348(&pos, vcall_get(self->owner, 0x18), 0x1000000000ULL, &list, 0, 0, 0, 0, 400.0f, -1.0f, 0.0f);
#else
    FUN_00322348(&pos, 400.0f, vcall_get(self->owner, 0x18), -1.0f, 0.0f, 0x1000000000ULL, &list, 0, 0, 0, 0);
#endif
    FUN_00181bd0();
    for (n = list.head; n; n = n->next) {
        Obj *o = n->obj;
        Item *p;

        FUN_0030c530(self->owner);
        if (actor_get_flags(o) & 0x4000000000ULL)
            FUN_0030c4c8(self->owner);
        p = 0;
        {
            Obj *owner = self->owner;
            Obj *l = vcall_get(o, 0x150);
            VEntry *e = VENT(l, 0x20);
            char *t = (char *)l + e->d;

            if (!((FindFn)e->f)(t, boss_EffectPersistantLightningBolt_type())) {
                p = boss_EffectPersistantLightningBolt_construct(FUN_0017b380(0x20), owner, o, 2.5f);
                l = vcall_get(o, 0x150);
                e = VENT(l, 0x10);
                if (((AddFn)e->f)((char *)l + e->d, p))
                    continue;
            }
        }
        if (p)
            ((DtorFn)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    }
    if (self)
        ((DtorFn)VENT(self, 0xA8)->f)((char *)self + VENT(self, 0xA8)->d, 3);
    list_free_all(&list);
    return 0;
}
