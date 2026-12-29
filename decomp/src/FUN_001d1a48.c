/* FUN_001d1a48: entrada de um estado do ator: escolhe a animação pelo tipo do herói, zera a
 * velocidade horizontal. Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Mover {
    VE *vt;
} Mover;

typedef struct State {
    char p0[0xC];
    VE *vt;                 /* 0x00C */
} State;

typedef struct Res {
    char *name;             /* 0x000 */
    char p4[0x28];
    void *anim2C;           /* 0x02C */
    char p30[0x324];
    void *anim354;          /* 0x354 */
} Res;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p4[0xA4];
    char model[4];          /* 0x0A8 */
    s8 combo;               /* 0x0AC */
    char pAD[0x15C - 0xAD];
    f32 f15C;               /* 0x15C */
    char p160[4];
    f32 f164;               /* 0x164 */
    char p168[0x214 - 0x168];
    V2 f214;                /* 0x214 */
    char p21C[0x260 - 0x21C];
    Res *res;               /* 0x260 */
    char p264[0x368 - 0x264];
    s32 kind;               /* 0x368 */
    char p36C[0x374 - 0x36C];
    s32 f374;               /* 0x374 */
    char p378[0x3DC - 0x378];
    s32 f3DC;               /* 0x3DC */
    char p3E0[8];
    s32 f3E8;               /* 0x3E8 */
    char p3EC[0x408 - 0x3EC];
    f32 f408;               /* 0x408 */
    f32 f40C;               /* 0x40C */
    char p410[0x72C - 0x410];
    State *states[22];      /* 0x72C */
    s32 state;              /* 0x784 */
    char p788[4];
    s32 f78C;               /* 0x78C */
    char p790[0x828 - 0x790];
    f32 f828;               /* 0x828 */
} Actor;

typedef struct Self {
    Actor *actor;           /* 0x00 */
    char p4[0xC];
    s32 f10;                /* 0x10 */
} Self;

typedef struct Info {
    s32 type;
    char pad[0xB4];
} Info;

typedef s32 (*CanFn)(void *, s32);
typedef Mover *(*MoverFn)(void *);
typedef V3 (*GetFn)(void *);
typedef void (*SetFn)(void *, Actor *, V3 *);

extern Info D_006C2D60[];
extern char D_003D7D30[];
extern char D_003D7D40[];

extern void debug_print(s32, char *, ...);
extern void FUN_00106a88(f32 blend, void *model, void *anim, s32 id);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00137280(Actor *, s32, s32, f32);
extern void FUN_001d2198(Self *);

static inline Mover *mover(Actor *a)
{
    VE *e = &a->vt[35];
    return ((MoverFn)e->f)((char *)a + e->d);
}

static inline V3 mover_get(Mover *m)
{
    VE *e = &m->vt[5];
    return ((GetFn)e->f)((char *)m + e->d);
}

static inline V2 v2(f32 x, f32 y)
{
    V2 r;
    r.x = x;
    r.y = y;
    return r;
}

void PlayerStateBlocking_v1(Self *self)
{
    Actor *a = self->actor;

    if (a->f3E8) {
        State *s = a->states[a->state];

        if (((CanFn)s->vt[5].f)((char *)s + s->vt[5].d, 0))
            a->f78C = 0;
        return;
    }
    debug_print(0x40000, D_003D7D30);
    {
        Actor *b = self->actor;
        f32 v;

        b->f828 = 0.0f;
        v = b->f828;
        b = self->actor;
        b->f40C = v;
        b->f408 = v;
    }
    if (!self->actor->f3DC) {
        if (D_006C2D60[self->actor->kind].type == 4)
            FUN_00106a88(0.05f, self->actor->model, self->actor->res->anim2C, 0x1803);
        else
            FUN_00106a88(0.05f, self->actor->model, self->actor->res->anim2C, 0x1806);
    } else {
        FUN_00106a88(0.05f, self->actor->model, self->actor->res->anim354, 0x1803);
    }
    {
        V2 z;

        z.x = 0.0f;
        z.y = 0.0f;
        self->actor->f214 = z;
    }
    if (!self->actor->f3DC && D_006C2D60[self->actor->kind].type != 1) {
        {
            void *anim = lump_get_entry(self->actor->res->name, D_003D7D40, 1);

            FUN_00106a88(0.1f, self->actor->model, anim, 0x3801);
        }
        self->actor->f15C = self->actor->f164 = 0.0f;
        if (D_006C2D60[self->actor->kind].type != 3)
            FUN_00137280(self->actor, 5, 0, 0.1f);
        else
            FUN_00137280(self->actor, 5, 1, 0.1f);
    } else {
        FUN_00137280(self->actor, self->actor->combo + 1, 0, 0.1f);
    }
    self->f10 = 0;
    self->actor->f374 = 0;
    FUN_001d2198(self);
    {
        V3 d;
        V3 *p = &d;
        Mover *m;

        d = mover_get(mover(self->actor));
        d.x = d.y = 0.0f;
        m = mover(self->actor);
        ((SetFn)m->vt[6].f)((char *)m + m->vt[6].d, self->actor, p);
    }
}
