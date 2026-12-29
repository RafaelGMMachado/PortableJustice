/* FUN_00219360 (TiaraProjectile): acertou o alvo travado: tres efeitos de pancada, dano e solta a trava.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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

extern s32 D_003F736C;
extern char D_003F8C40[];
extern char D_003DCA30[];
extern Actor *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern void *lump_get_entry(char *, char *, s32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern V3 FUN_00188d68(void *);
extern s32 FUN_00123e70(Actor *, void *, BYREF(V3), s32, f32, f32, f32, s32, s32, u32, u32);
extern void FUN_00219728(Tiara *, Actor *, f32);

static inline V3 *o_pos(void *p) { VE *e = &((Actor *)p)->vt[1]; return ((V3 *(*)(void *))e->f)((char *)p + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline s32 h_empty(Handle *h) { s32 r = 0; if (!h->p || !h->p->obj) r = 1; return r; }

void TiaraProjectile_v26(Tiara *self, s32 a1, Actor *o)
{
    if (!h_empty(&self->lock) && o == handle_target(&self->lock)) {
        V3 p;
        V3 off;
        V3 t;
        V3 r1;
        V3 r2;

        {
            Actor *who = handle_target(&self->lock);
            void *tex = lump_get_entry(D_003F8C40, D_003DCA30, 1);

            p = *o_pos(self);
            FUN_00123e70(who, tex, BYREF_ARG(p), FUN_00188c60(self) % 30, 1.0f, 2.0f, 3.0f, 0, 0x7FFF, 0x20C8C8C8, 0x10FFFFFF);
        }
        {
            Actor *who = handle_target(&self->lock);
            void *tex = lump_get_entry(D_003F8C40, D_003DCA30, 1);
            V3 *q = o_pos(self);

            r1 = FUN_00188d68(self);
            v3_mul(&t, &r1, 3.0f);
            v3_mul(&off, &t, FUN_00188c88(self));
            v3_add(&p, q, &off);
            FUN_00123e70(who, tex, BYREF_ARG(p), FUN_00188c60(self) % 30, 1.0f, 2.0f, 3.0f, 0, 0x7FFF, 0x20C8C8C8, 0x10FFFFFF);
        }
        {
            Actor *who = handle_target(&self->lock);
            void *tex = lump_get_entry(D_003F8C40, D_003DCA30, 1);
            V3 *q = o_pos(self);

            r2 = FUN_00188d68(self);
            v3_mul(&t, &r2, 3.0f);
            v3_mul(&off, &t, FUN_00188c88(self));
            v3_add(&p, q, &off);
            FUN_00123e70(who, tex, BYREF_ARG(p), FUN_00188c60(self) % 30, 1.0f, 2.0f, 3.0f, 0, 0x7FFF, 0x20C8C8C8, 0x10FFFFFF);
        }
        FUN_00219728(self, handle_target(&self->lock), self->damage);
        handle_set(&self->lock, 0);
        self->hit = 1;
        self->lostAt = D_003F736C;
        self->fB4 = 0;
    }
}
