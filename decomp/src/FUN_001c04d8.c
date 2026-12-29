#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 delta; s16 index; void *fn; } VE;

typedef struct Obj {
    char *vt;
} Obj;

typedef struct Found {
    char pad0[8];
    char *vt;           /* 0x8 */
} Found;

typedef struct Target {
    char pad0[0x2C];
    char *vt;           /* 0x2C */
} Target;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    s32 x8;
    Target *obj;        /* 0xC */
} Node;

typedef struct Iter {
    Node *head;
    Node *cur;
    s32 x8;
    s32 xC;
    s64 mask;
    s64 pad;
} Iter;

typedef struct Actor {
    char pad0[0x3D0];
    char *vt;           /* 0x3D0 */
} Actor;

typedef struct Anim {
    char pad0[0x30];
    char *vt;           /* 0x30 */
} Anim;

typedef struct Self {
    char *vt;           /* 0x0 */
    char pad4[0x54];
    char *vt58;         /* 0x58 */
    char pad5C[0x2E4];
    Obj owner;          /* 0x340 */
    char pad344[0x24];
    s32 player;         /* 0x368 */
    char pad36C[0x49C - 0x36C];
    Actor *actor;       /* 0x49C */
    void *effect;       /* 0x4A0 */
    char pad4A4[0x4F4 - 0x4A4];
    char *vt4F4;        /* 0x4F4 */
    char pad4F8[0x5E8 - 0x4F8];
    char *vt5E8;        /* 0x5E8 */
    char pad5EC[0x690 - 0x5EC];
    char *vt690;        /* 0x690 */
    char pad694[0x6C8 - 0x694];
    char *vt6C8;        /* 0x6C8 */
    char pad6CC[0x830 - 0x6CC];
    Anim *anim;         /* 0x830 */
} Self;

typedef struct Player {
    char pad0[0x6C];
    s32 x6C;
    char pad70[0x48];
} Player;

extern char D_003B67D8[];
extern char D_003B6750[];
extern char D_003B7F78[];
extern char D_003B7F38[];
extern char D_003B7E18[];
extern char D_003B7C18[];
extern s8 D_003F7D56;
extern Player D_006C2D60[];

extern void *EffectPlayerRegenerate_type(void);
extern s32 FUN_001ccca8(s32);
extern void FUN_001ccd58(s32);
extern void FUN_00174ce0(Iter *, void *, s64);
extern void FUN_00174dc8(Iter *);
extern void FUN_00174d78(Iter *, s32);
extern void players_refresh_lists(void);
extern void FUN_00196ee8(void *, s32);
extern void list_free_all(void *);
extern void StandardMaster_destroy(void *, s32);
extern void FUN_00108510(void *, s32);
extern void FUN_001730e0(void *, s32);
extern void Creature_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

static inline void vdestroy(void *obj, char *vt, s32 off)
{
    VE *e = (VE *)(vt + off);
    ((void (*)(void *, s32))e->fn)((char *)obj + e->delta, 3);
}

/* Destrutor. Nomes são hipóteses. */
void Player_destroy(Self *self, s32 flags)
{
    Obj *owner = &self->owner;
    Found *found;
    char *list;

    self->vt58 = D_003B6750;
    self->vt = D_003B67D8;
    {
        VE *e = (VE *)(owner->vt + 0x20);
        found = ((Found *(*)(void *, void *))e->fn)((char *)owner + e->delta, EffectPlayerRegenerate_type());
    }
    if (found)
        vdestroy(found, found->vt, 0xA8);
    if (FUN_001ccca8(self->player))
        FUN_001ccd58(self->player);
    list = (char *)self + 0x824;
    {
        Iter it;

        FUN_00174ce0(&it, list, 0);
        {
            Node *n;

            while ((n = it.cur) != 0) {
                if (n->obj)
                    vdestroy(n->obj, n->obj->vt, 8);
                FUN_00174dc8(&it);
            }
        }
        FUN_00174d78(&it, 2);
    }
    {
        VE *e = (VE *)(self->owner.vt + 0x60);
        ((void (*)(void *))e->fn)((char *)owner + e->delta);
    }
    if (!D_003F7D56)
        D_006C2D60[self->player].x6C = 0;
    players_refresh_lists();
    if (self->actor) {
        vdestroy(self->actor, self->actor->vt, 0x10);
        self->actor = 0;
    }
    if (self->anim)
        vdestroy(self->anim, self->anim->vt, 8);
    if (self->effect)
        FUN_00196ee8(self->effect, 3);
    self->effect = 0;
    list_free_all(list);
    StandardMaster_destroy((char *)self + 0x79C, 2);
    self->vt6C8 = D_003B7F78;
    list_free_all((char *)self + 0x6D0);
    self->vt690 = D_003B7F38;
    list_free_all((char *)self + 0x698);
    self->vt5E8 = D_003B7E18;
    list_free_all((char *)self + 0x5EC);
    self->vt4F4 = D_003B7C18;
    list_free_all((char *)self + 0x504);
    list_free_all((char *)self + 0x500);
    list_free_all((char *)self + 0x4FC);
    FUN_00108510((char *)self + 0x4A4, 2);
    FUN_001730e0((char *)self + 0x458, 2);
    FUN_001730e0((char *)self + 0x41C, 2);
    Creature_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
