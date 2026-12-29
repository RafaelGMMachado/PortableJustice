/* FUN_002c8ae8: passo de um chefe que prende os dois jogadores em suportes: aviso, captura, soltura conforme a
 * distancia e escolha da proxima etapa. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void *f; } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Actor {
    VE *vt;
    char p4[0x3E0];
    s32 f3E4;
    s32 f3E8;
    char p3EC[4];
    s32 f3F0;
    char p3F4[0xC];
    s32 f400;
    char p404[0x2F4];
    char f6F8[0x8C];
    s32 state;              /* 0x784 */
} Actor;
typedef struct Slot { Actor *obj; Any *ctl; char p8[0xB0]; } Slot;
typedef struct Game { char p0[0x6C]; Slot s[2]; } Game;
typedef struct Trap {
    char p0[0x174];
    s32 f174;
    char p178[0x1C];
    s32 f194;
    s32 f198;
    s32 f19C;
} Trap;
typedef struct Traps { Trap *v[6]; } Traps;
typedef struct Place { V3 at; char pC[0xC]; } Place;
typedef struct Cfg { char p0[0x64]; u16 f64; } Cfg;

typedef struct Self {
    char p0[0x4B8];
    s32 frame;              /* 0x4B8 */
    char p4BC[0x18];
    s32 mode;               /* 0x4D4 */
    s32 f4D8;
    s32 f4DC;
    s32 f4E0;
    char p4E4[0x30];
    Traps traps;            /* 0x514 */
    Place place[6];         /* 0x52C */
    s32 held;               /* 0x5BC */
    s32 f5C0;
    char p5C4[0x14];
    u16 f5D8;
    char p5DA[2];
    s32 f5DC;
    char p5E0[0x48];
    s32 sound;              /* 0x628 */
} Self;

extern Game D_006C2D60;
extern struct { Cfg *p; } D_003FABF8;
extern V3 D_006BC8F0;
extern char D_003E6D30[], D_003E6D48[], D_003E6D58[];

extern f32 sqrtf(f32);
extern void FUN_002caaf0(Self *, s32);
extern void FUN_002cae10(Self *, char *);
extern void FUN_002c87e8(Self *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_002a4920(Trap *, Actor *, s32);
extern void FUN_002a4a90(Trap *, Actor *, s32);
extern void FUN_002a4a28(Trap *, Actor *, s32);
extern void PlayerStateCasting_v2(void *);
extern void FUN_001cd6c0(Actor *, BYREF(V3));
extern s32 FUN_001ccca8(s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern s32 FUN_002c5898(Self *, s32);
extern s32 FUN_002c58a8(Self *, s32);

static inline s32 gt(s32 a, s32 b) { return a > b; }
static inline s32 dead(void *o) { return (actor_get_flags(o) & 0x800000) != 0; }
static inline V3 *getpos(void *o)
{
    VE *e = &((Any *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline f32 dist(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}
static inline Actor **player(s32 i)
{
    Game *g = &D_006C2D60;
    Slot *s = g->s;

    return &s[i].obj;
}
static inline Trap **trap(Traps *t, s32 i) { return &t->v[i]; }

void FUN_002c8ae8(Self *self)
{
    V3 v;
    s32 t;
    s32 a, b;

    if (self->frame == 120) {
        FUN_002caaf0(self, -1);
        FUN_002cae10(self, D_003E6D30);
    }
    if (!gt(self->frame, 120))
        return;
    if (self->frame == 260)
        FUN_002c87e8(self);
    t = self->frame - 120;
    if (t == 1) {
        if (!(actor_get_flags(self->traps.v[0]) & 0x800000))
            FUN_002a4920(self->traps.v[0], D_006C2D60.s[0].obj, 0);
        if (!(actor_get_flags(self->traps.v[5]) & 0x800000))
            FUN_002a4920(self->traps.v[5], D_006C2D60.s[1].obj, 0);
    }
    if (!(actor_get_flags(self->traps.v[0]) & 0x800000))
        self->traps.v[0]->f174 = 0;
    if (!(actor_get_flags(self->traps.v[5]) & 0x800000))
        self->traps.v[5]->f174 = 0;
    if (!(actor_get_flags(self->traps.v[0]) & 0x800000) && self->traps.v[0]->f19C) {
        s32 i;

        for (i = 0; i < 2; i++) {
            (*player(i))->f3E8 = 1;
            (*player(i))->f3F0 = 1;
            (*player(i))->f3E4 = 1;
            (*player(i))->f400 = 1;
            (*player(i))->f3E4 = 1;
            if ((*player(i))->state == 0x11)
                PlayerStateCasting_v2((*player(i))->f6F8);
        }
    }
    a = 2;
    b = 3;
    if (self->mode == 0) {
    } else if (self->mode == 1) {
        a = 1;
        b = 4;
    } else if (self->mode == 2) {
        a = 0;
        b = 5;
    }
    if ((self->traps.v[0]->f198 || self->traps.v[5]->f198) && !self->held) {
        Game *g = &D_006C2D60;

        v = self->place[a].at;
        FUN_001cd6c0(g->s[0].obj, BYREF_ARG(v));
        v = self->place[b].at;
        FUN_001cd6c0(g->s[1].obj, BYREF_ARG(v));
        FUN_00188fd0(g->s[0].obj, actor_get_flags(g->s[0].obj) | 0x200000);
        FUN_00188fd0(g->s[1].obj, actor_get_flags(g->s[1].obj) | 0x200000);
        self->held = 1;
        self->f5C0 = 1;
        self->f5D8 = D_003FABF8.p->f64;
        self->f5DC = 0;
        if (self->mode == 2) {
            FUN_002a4a90(*trap(&self->traps, a), g->s[0].obj, 0);
            FUN_002a4a90(*trap(&self->traps, b), g->s[1].obj, 0);
        }
    }
    if (t >= 240) {
        Game *g = &D_006C2D60;
        f32 d0 = dist(&D_006BC8F0, getpos(g->s[0].obj));
        f32 d1 = dist(&D_006BC8F0, getpos(g->s[1].obj));
        f32 d = 200.0f;

        if (d0 < d1 && !(actor_get_flags(g->s[0].obj) & 0x800000))
            d = d0;
        else if (d1 < d0 && !(actor_get_flags(D_006C2D60.s[1].obj) & 0x800000))
            d = d1;
        if (d < 400.0f && self->mode != 2 && !(actor_get_flags(*trap(&self->traps, a)) & 0x800000)
            && !(actor_get_flags(*trap(&self->traps, b)) & 0x800000) && !(*trap(&self->traps, a))->f194) {
            s32 i;

            FUN_002a4a28(*trap(&self->traps, a), D_006C2D60.s[0].obj, 0);
            FUN_002a4a28(*trap(&self->traps, b), D_006C2D60.s[1].obj, 0);
            FUN_00188fd0(*trap(&self->traps, a), actor_get_flags(*trap(&self->traps, a)) & ~((s64)0x8000 << 24));
            FUN_00188fd0(*trap(&self->traps, b), actor_get_flags(*trap(&self->traps, b)) & ~((s64)0x8000 << 24));
            for (i = 0; i < 2; i++) {
                if (FUN_001ccca8(i)) {
                    Any *c = D_006C2D60.s[i].ctl;
                    VE *e = &c->vt[7];

                    ((void (*)(void *))e->f)((char *)c + e->d);
                }
            }
        }
    }
    if (self->held && !(actor_get_flags(self->traps.v[a]) & 0x800000) && (self->traps.v[a])->f19C) {
        FUN_00188fd0(D_006C2D60.s[0].obj, actor_get_flags(D_006C2D60.s[0].obj) & ~0x200000);
        FUN_00188fd0(D_006C2D60.s[1].obj, actor_get_flags(D_006C2D60.s[1].obj) & ~0x200000);
    }
    if (!(actor_get_flags(*trap(&self->traps, a)) & 0x800000) && !(actor_get_flags(*trap(&self->traps, b)) & 0x800000)
        && ((*trap(&self->traps, a))->f198 || (*trap(&self->traps, b))->f198)) {
        s32 i;

        if (self->sound == -1) {
            self->sound = FUN_001a43f8(lump_get_entry(D_003E6D48, D_003E6D58, 1), D_006C2D60.s[0].obj, 1.0f);
            FUN_001a36b8(self->sound);
        }
        self->f5C0 = 0;
        for (i = 0; i < 2; i++) {
            (*player(i))->f3E8 = 0;
            (*player(i))->f3F0 = 0;
            (*player(i))->f3E4 = 0;
            (*player(i))->f400 = 0;
            (*player(i))->f3E4 = 0;
        }
        FUN_002c5898(self, 2);
        self->held = 0;
        if (!self->f4D8)
            FUN_002c58a8(self, 1);
        else if (!self->f4DC)
            FUN_002c58a8(self, 2);
        else if (!self->f4E0)
            FUN_002c58a8(self, 3);
    }
}
