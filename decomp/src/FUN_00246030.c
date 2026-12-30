/* FUN_00246030 (SpellBCPowerKick): aplica o golpe em todos os alvos em volta do dono; last = ultimo chute.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x318];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellBCPowerKick {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 ev;                 /* 0x38 */
    s32 snd;                /* 0x3C */
    void *anim;             /* 0x40 */
} SpellBCPowerKick;

typedef struct Node { struct Node *next, *prev; char p8[4]; Actor *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003D8E50[], D_003F89A8[];

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
extern f32 FUN_0019f790(SpellBCPowerKick *);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_001acd30(Actor *, Actor *, char *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00125130(Actor *, s32, s32, Actor *);
extern void list_free_all(List *);

static inline V3 *o_pos(Actor *o)
{
    return ((V3 *(*)(void *))o->vt[1].f)((char *)o + o->vt[1].d);
}

static inline s32 o_yaw(Actor *o)
{
    return ((s32 (*)(void *))o->vt[3].f)((char *)o + o->vt[3].d);
}

static inline f32 o_rad(Actor *o)
{
    return ((f32 (*)(void *))o->vt[5].f)((char *)o + o->vt[5].d);
}

static inline Actor *o_life(Actor *o)
{
    return ((Actor *(*)(void *))o->vt[0x29].f)((char *)o + o->vt[0x29].d);
}

static inline f32 life_get(Actor *o)
{
    return ((f32 (*)(void *))o->vt[0xB].f)((char *)o + o->vt[0xB].d);
}

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(SpellBCPowerKick *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(SpellBCPowerKick *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline s32 irand(SpellBCPowerKick *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(SpellBCPowerKick *r) { return irand(r) * (1.0f / 65536.0f); }

void FUN_00246030(SpellBCPowerKick *self, s32 last)
{
    List list;
    V3 pos;
    s64 mask;
    Node *it;
    f32 dmg, dmg2, hp;

    mask = ((s64)0xB002 << 22) | 0x200;
    FUN_00181bb8(&mask);
    list.head = 0;
    pos = *o_pos(self->o);
    FUN_00322300(BYREF_ARG(pos), o_yaw(self->o), 0, &list, 0, 1, o_rad(self->o) * 4.0f, 120.0f, 0.0f);
    it = list.head;
    dmg = FUN_0019f790(self);
    dmg2 = dmg + stat(self, D_003D8E50) * dmg;
    for (; it; it = it->next) {
        Actor *t = it->obj;
        u32 flags = 0x8000001;

        FUN_001acd30(t, self->o, self->def->name);
        if (last)
            flags = 0x20001;
        if (last && frand(self) < stat(self, D_003F89A8))
            flags |= 0x800;
        hp = life_get(o_life(t));
        FUN_00163408(dmg, dmg2, t, self->o, flags, 0, 0, 0, 0);
        if (hp != life_get(o_life(t)))
            FUN_00125130(self->o, 3, last ? 2 : 0, 0);
    }
    FUN_00181bd0();
    list_free_all(&list);
}
