/* FUN_00217ea0 (TiaraProjectile): destrutor: devolve a tiara a cabeca do heroi e solta som, rastro e handles.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8C3C, 4");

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

extern VE D_003B9AA8[];
extern struct { Tiara *p; } D_003F8C3C;
extern Actor *handle_target(Handle *);
extern void FUN_001a4038(s32);
extern void FUN_0018e298(s32);
extern void list_free_all(Handle *);
extern void Projectile_v21(void *, s32);
extern void FUN_0017b3b0(void *);

static inline Actor *o_body(void *p) { VE *e = &((Actor *)p)->vt[39]; return ((Actor *(*)(void *))e->f)((char *)p + e->d); }
static inline void o_show(void *p, s32 a) { VE *e = &((Actor *)p)->vt[9]; ((void (*)(void *, s32))e->f)((char *)p + e->d, a); }

void TiaraProjectile_destroy(Tiara *self, s32 flags)
{
    Handle *hero = &self->hero;

    self->vt = D_003B9AA8;
    D_003F8C3C.p = 0;
    if (self->hero.p)
        o_show(o_body(handle_target(hero)), 0);
    if (self->sound != -1) {
        FUN_001a4038(self->sound);
        self->sound = -1;
    }
    FUN_0018e298(self->trail);
    list_free_all(&self->last);
    list_free_all(&self->lock);
    list_free_all(hero);
    Projectile_v21(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
