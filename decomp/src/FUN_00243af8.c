/* FUN_00243af8 (SpellGothamGirl): quadro da magia: procura o alvo à frente, vira o dono para ele e aplica os golpes. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 slot;               /* 0x368 */
    char p36C[0x2C4];
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

/* golpe da animação: quando acontece e o osso atingido */
typedef struct Hit { f32 time; s32 bone; } Hit;

typedef struct SpellGothamGirl {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    Hit hit[6];             /* 0x30 */
    s32 count;              /* 0x60 */
    s32 cur;                /* 0x64 */
    s32 end;                /* 0x68 */
    void *anim;             /* 0x6C */
    s32 ev;                 /* 0x70 */
} SpellGothamGirl;

typedef SpellGothamGirl Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }

/* vira o ator para um ponto (entrada 0x180 da vtable) */
typedef void (*PFLook)(void *, s32, V3 *);

typedef struct Forced { s32 n; } Forced;
extern Forced D_003F7F60;

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

extern char *D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);

/* Valor do poder no nível atual. */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

/* sorteio do próprio objeto (LCG), de 0 a 1 */
static inline s32 irand(Self *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}
static inline f32 frand(Self *r) { return irand(r) * (1.0f / 65536.0f); }

typedef struct Link { struct Link *next, *prev; char p8[4]; Actor *obj; } Link;
typedef struct List { Link *head; s32 pad[3]; } List;

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3, f32, s16, f32, f32, s64, List *, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s16, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern s64 actor_get_flags(void *);
extern void list_free_all(List *);

static inline void l_free(List *l) { list_free_all(l); }

extern s32 D_003F736C;
extern char D_003D8E50[], D_003F89A8[];
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_00108660(void *, s32, f32);
extern f32 FUN_0019f790(Self *);
extern void FUN_001acd30(void *, void *, void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_001ade60(V3 *, Actor *, Actor *, s32, f32);
extern void FUN_00125130(Actor *, s32, s32, Actor *);

#ifdef __mips__
void SpellGothamGirl_v4(Self *self, V3 pos, s16 ang)
#else
void SpellGothamGirl_v4(Self *self, BYREF_PARAM(V3, pos), s16 ang)
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    List list;
    V3 v;
    s64 mask;
    Link *it;
    Actor *t;
    f32 dmg, dmg2;

    list.head = 0;
    t = 0;
    mask = (((s64)0x8002 << 20) | 0x8080) << 2;
    FUN_00181bb8(&mask);
#ifdef __mips__
    FUN_00322300(pos, 36.0f, ang, 80.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 1);
#else
    FUN_00322300(BYREF_ARG(pos), ang, (s64)0x9000 << 21, &list, 0, 1, 36.0f, 80.0f, 0.0f);
#endif
    FUN_00181bd0();
    for (it = list.head; it; it = it->next) {
        Actor *o = it->obj;

        if (actor_get_flags(o) & ((s64)0x8000 << 21)) {
            t = o;
            break;
        }
    }
    if (!t && list.head)
        t = list.head->obj;
    if (t) {
        Actor *o = self->o;
        VE *e = VENT(o, 0x180);
        char *th = (char *)o + e->d;

        v = *o_pos(t);
        ((PFLook)e->f)(th, 0, &v);
    }
    if (self->ev && !FUN_00108860(self->o->pool, self->anim, self->ev, 1)) {
        self->cur++;
        if (self->cur < self->count)
            self->ev = FUN_00108660(self->anim, 3, self->hit[self->cur].time);
        else
            self->ev = 0;
        dmg = FUN_0019f790(self);
        dmg2 = dmg + dmg * stat(self, D_003D8E50);
        if (t) {
            u32 flags;

            FUN_001acd30(t, self->o, self->def->name);
            v = *o_pos(self->o);
            FUN_001ade60(&v, self->o, t, 0, 10.0f);
            flags = self->ev ? 0x4000001 : 0x8000001;
            if (frand(self) < stat(self, D_003F89A8))
                flags |= 0x800;
            FUN_00163408(dmg, dmg2, t, self->o, flags, 0, 0, 0, 0);
            FUN_00125130(self->o, self->hit[self->cur - 1].bone, self->ev ? 0 : 2, t);
        }
    }
    if (D_003F736C == self->end) {
        VE *e = &self->vt[2];

        ((void (*)(void *))e->f)((char *)self + e->d);
        l_free(&list);
        return;
    }
    l_free(&list);
}
