/* FUN_00229e90 (SpellSupersonicEvade): estado 0: vira o dono e escolhe como alvo o inimigo valido mais perto
   (ate 300 unidades). Nomes sao hipoteses. */

#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x10C];       /* 0x0A8 */
    struct Node *lock;      /* 0x1B4 */
    char p1B8[0xA8];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x18];
    s32 f3F8;               /* 0x3F8 */
    char p3FC[0x330];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 f4, f8;
    Actor *obj;             /* 0x0C */
} Node;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef void *(*PFP)(void *);

typedef f32 (*PFF)(void *);

typedef s32 (*PFI)(void *);

typedef struct SpellSupersonicEvade {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 wait;               /* 0x34 */
    Handle target;          /* 0x38 */
} SpellSupersonicEvade;

typedef SpellSupersonicEvade Self;

extern Actor *D_003F9A8C;

extern void handle_set(Handle *, void *);

extern s64 actor_get_flags(void *);

extern void FUN_001c9ed0(void *, s32, TargetMask, s32, f32, f32, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline s32 o_state(void *o) { VE *e = VENT(o, 0x98); return ((PFI)e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

void FUN_00229e90(Self *self)
{
    Node *n;

    if (self->wait)
        return;
    {
        Actor *o = self->o;
        f32 r = o_rad(o);

        FUN_001c9ed0(o, self->o->f3DC, -1, 0, r, 300.0f, 110.0f);
    }
    n = self->o->lock;
    if (!n) {
        handle_set(&self->target, 0);
    } else {
        f32 best = 90050.0f;

        for (; n; n = n->next) {
            Actor *t = n->obj;

            if ((actor_get_flags(t) & ((s64)0x8000 << 21)) && !(actor_get_flags(t) & ((s64)0x8000 << 26)) && !(o_state(t) & 2)) {
                Actor *q = n->obj;

                if (q != D_003F9A8C && !(actor_get_flags(q) & ((s64)0x8000 << 24))) {
                    V3 d;
                    f32 dist;

                    v3_sub(&d, o_pos(q), o_pos(self->o));
                    dist = v3_dot(&d, &d);
                    if (dist < best) {
                        handle_set(&self->target, q);
                        best = dist;
                    }
                }
            }
        }
    }
    self->state = 1;
}
