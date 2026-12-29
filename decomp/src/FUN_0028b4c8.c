#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    s32 x, y, z;
} V3;

typedef struct Handle {
    void *p;
    s32 pad[3];
} Handle;

typedef struct Actor {
    char pad0[0x5C];
    Handle target;
} Actor;

typedef struct Def {
    char pad0[0x300];
    s32 kind;
} Def;

typedef struct Item {
    char pad0[8];
    s32 count;
    Def *def;
} Item;

typedef struct Panel {
    char pad0[0x10];
    char *vt;
    s32 count;
    V3 pos;
} Panel;

extern char D_003BF0A8[];
extern u32 D_003F7F60;
extern void ProjectileEffect_construct(Panel *, Actor *, s32);
extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void list_free_all(Handle *);
extern Item *FUN_001d2720(void *);
extern void FUN_001894d0(V3 *, void *, s32);

static inline u32 LevelOr(u32 level, u32 def)
{
    u32 v = def;

    if (level >= 1 && level <= 5)
        v = level;
    return v;
}

static inline void V3Init(V3 *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

static inline void HandleCopy(Handle *d, Handle *s)
{
    d->p = 0;
    handle_set(d, handle_target(s));
}

Panel *PsychicPulseEffect_construct(Panel *self, Actor *owner, s32 baseArg)
{
    Handle t;
    Handle *src = &owner->target;
    s64 flags;

    ProjectileEffect_construct(self, owner, baseArg);
    self->vt = D_003BF0A8;
    self->count = 1;
    V3Init(&self->pos);
    HandleCopy(&t, src);
    flags = actor_get_flags(handle_target(&t));
    list_free_all(&t);
    if (flags & 0x100000) {
        Handle u;
        char *tgt;
        Item *item;

        HandleCopy(&u, src);
        tgt = (char *)handle_target(&u);
        list_free_all(&u);
        item = FUN_001d2720(tgt + 0x6F8);
        if (item != 0 && item->def->kind == 0x18) {
            self->count = LevelOr(D_003F7F60, item->count);
        }
    }
    {
        V3 pos;
        V3 *out = &pos;

        HandleCopy(&t, src);
        {
            void *tg = handle_target(&t);
            s32 kind = 9;

            asm("" : "=r"(tg) : "0"(tg)); /* só ordem: li a2 depois do move a1 */
            FUN_001894d0(out, tg, kind);
        }
        self->pos = *out;
        list_free_all(&t);
    }
    FUN_00188fd0(owner, actor_get_flags(owner) | ((s64)0x8000 << 20));
    return self;
}
