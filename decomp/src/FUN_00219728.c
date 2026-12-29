/* FUN_00219728 (TiaraProjectile): fere o alvo uma vez, em nome do heroi que lancou a tiara. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8C38, 4");

#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x25C];
    void **names;           /* 0x260 */
} Actor;

typedef struct Node { char p00[0xC]; Actor *obj; } Node;
typedef struct Handle { Node *p; } Handle;

typedef struct Tiara {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[0x68];
    s32 maxLocks;           /* 0x78 */
    Handle hero;            /* 0x7C */
    V3 vel;                 /* 0x80 */
    f32 damage;             /* 0x8C */
    void *model;            /* 0x90 */
    void *tex;              /* 0x94 */
    Handle lock;            /* 0x98 */
    s32 trail;              /* 0x9C */
    s32 locks;              /* 0xA0 */
    s32 homing;             /* 0xA4 */
    s32 hit;                /* 0xA8 */
    s32 age;                /* 0xAC */
    s32 lostAt;             /* 0xB0 */
    s32 fB4;                /* 0xB4 */
    s32 sound;              /* 0xB8 */
    s16 angle;              /* 0xBC */
    s32 explodeAt;          /* 0xC0 */
    V3 fC4;                 /* 0xC4 */
    Handle last;            /* 0xD0 */
    s32 stuck;              /* 0xD4 */
} Tiara;

extern f32 D_003F8C38;
extern char D_003F8C50[8];
extern s64 actor_get_flags(void *);
extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern s32 FUN_001acb98(void *, char *);
extern void FUN_001acd30(void *, void *, char *);
extern f32 FUN_00188c88(void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

static inline s32 is_last(Tiara *self, void *o)
{
    s32 r = 0;

    if (self->last.p)
        r = self->last.p->obj == o;
    return r;
}

void FUN_00219728(Tiara *self, Actor *o, f32 dmg)
{
    if (o != 0 && !(actor_get_flags(o) & 0x800000) && !is_last(self, o)) {
        Actor *hero = handle_target(&self->hero);
        u32 flags = 0x8000480;

        if (FUN_001acb98(hero, D_003F8C50))
            flags = 0x8000580;
        FUN_001acd30(o, hero, D_003F8C50);
        if (FUN_00188c88(self) < D_003F8C38)
            flags |= 0x800;
        FUN_00163408(dmg, dmg, o, hero, flags, 0, 0, 0, 0);
        handle_set(&self->last, o);
    }
}
