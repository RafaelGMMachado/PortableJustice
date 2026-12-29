/* FUN_00138ae8: fabrica do item (FUN_00138d00, 0x2D4 bytes) posto na lista do ator, se o
 * ator tiver alvo com quadros e nao houver um item igual. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Item { s32 f0; s32 f4; VEnt *vt; } Item;
typedef struct Creature { char pad[0x368]; s32 slot; } Creature;
typedef struct Player { s32 state; char pad4[0xB4]; } Player;

extern Player D_006C2D60[];
extern void Player_type(void);
extern void GameObject_type(void);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern s64 actor_get_flags(void *self);
extern s32 FUN_00180d48(void *anim);
extern void *SpellWhirlwind_type(void);
extern s32 FUN_001ca3b0(void *creature, void *arg);
extern void *LoogieStuckOnYouEffect_type(void);
extern void *FUN_0017b380(s32 size);
extern Item *LoogieStuckOnYouEffect_construct(void *mem, void *self, s32 a, s32 b, s32 c);

#define VENT(o, off) ((VEnt *)((char *)(o)->vt + (off)))
#define GET(o, off) (((Obj * (*)(void *)) VENT(o, off)->f)((char *)(o) + VENT(o, off)->d))

static inline void *anim_of(Obj *o) {
    Obj *s = GET(o, 0x138);
    return ((void *(*)(void *))VENT(s, 0x10)->f)((char *)s + VENT(s, 0x10)->d);
}

static inline void *dcast(Obj *p) {
    VEnt *vt;

    if (!p)
        return 0;
    vt = p->vt;
    return lib_dynamic_cast(vt->f, (void *)Player_type, 1, (char *)p + vt->d, (void *)GameObject_type, p);
}

static inline s32 List_add(Obj *l, Item *p) {
    return ((s32 (*)(void *, Item *))VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

s32 FUN_00138ae8(Obj *self, s32 a, s32 b, s32 c) {
    Item *p;
    Obj *l;

    if (a != 0 && anim_of(self) && FUN_00180d48(anim_of(self)) > 0) {
        if (actor_get_flags(self) & 0x100000) {
            Creature *cr = dcast(self);

            if (D_006C2D60[cr->slot].state == 4 && FUN_001ca3b0(cr, SpellWhirlwind_type()))
                return 0;
        }
        l = GET(self, 0x150);
        {
            VEnt *e = VENT(l, 0x20);
            char *o = (char *)l + e->d;

            if (((s32 (*)(void *, void *))e->f)(o, LoogieStuckOnYouEffect_type()))
                return 0;
        }
        p = LoogieStuckOnYouEffect_construct(FUN_0017b380(0x2D4), self, a, b, c);
        if (List_add(GET(self, 0x150), p))
            return 1;
        if (p != 0)
            ((void (*)(void *, s32))VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    }
    return 0;
}
