/* FUN_0023f0a0 (SpellNthDegree): no quadro do golpe solta a explosao, treme a camera e queima quem
   esta no raio e abaixo da cabeca do dono; no fim da animacao encerra a magia. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

/* Entrada de vtable do g++ 2.95: { delta, indice, funcao }. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 0x006];
    s32 pool;               /* 0x0A8 */
    s8 slot;                /* 0x0AC */
    char p0AD[0x260 - 0x0AD];
    char **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x6F8 - 0x3E0];
    char action[4];         /* 0x6F8 */
} Owner;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    s32 f4, f8;
    Owner *obj;             /* 0x0C */
} Node;

typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Forced { s32 n; } Forced;

/* Parte comum das magias (construtor FUN_0019f2c8). */
#define SPELL_BASE \
    s32 x00; \
    u32 seed;               /* 0x04 */ \
    s32 level;              /* 0x08 */ \
    Def *st;                /* 0x0C */ \
    Owner *o;               /* 0x10 */ \
    f32 x14;                /* 0x14 */ \
    s32 mode;               /* 0x18 */ \
    s32 x1C;                /* 0x1C */ \
    s32 x20;                /* 0x20 */ \
    s32 x24;                /* 0x24 */ \
    s32 end;                /* 0x28 */ \
    void *vt                /* 0x2C */

typedef struct NthDegree {
    SPELL_BASE;
    s32 tEnd;               /* 0x30 */
    s32 t1;                 /* 0x34 */
    void *anim;             /* 0x38 */
} NthDegree;

extern Forced D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nivel do poder: o global de teste vale so de 1 a 5. */
static inline s32 get_level(NthDegree *self)
{
    s32 n = self->level;

    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* Valor do poder no nivel atual. */
static inline f32 stat(NthDegree *self, void *tbl)
{
    Info *info = &self->st->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)get_level(self)]);
}

static inline V3 *o_pos(Owner *o)
{
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 o_height(Owner *o)
{
    VE *e = &o->vt[7];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

extern s32 D_003F736C;
extern struct { u32 seed; } D_003F7278;
extern char D_003F8978[];
extern char D_006C6850[];

extern s32 FUN_00108860(void *, void *, s32, s32);
extern V3 FUN_001894d0(void *, s32);
extern void floor_sprite_add_rotated(V3 *, s16, s32, s32, s32, f32);
extern void FUN_001292c0(void *, V3 *, s32, s32, void *, s32, f32, f32);
extern void FUN_0015ead0(s32, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3 *, f32, s32, f32, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern f32 FUN_0019f790(NthDegree *);
extern void FUN_001acd30(void *, void *, void *);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif
extern void list_free_all(void *);

static inline s32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline u32 srnd(NthDegree *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline void list_free(List *l)
{
    list_free_all(l);
}

#ifdef __mips__
void SpellNthDegree_v4(NthDegree *self, V3 unused)
#else
void SpellNthDegree_v4(NthDegree *self, BYREF_PARAM(V3, unused))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, unused)
#endif
    if (self->t1 && !FUN_00108860(&self->o->pool, self->anim, self->t1, 1)) {
        V3 pos;
        List list;
        s64 mask;
        Node *n;
        f32 r;
        f32 dmg;

        pos = FUN_001894d0(self->o, 0x13);
        { s32 k = rnd() % 3 | 4; floor_sprite_add_rotated(&pos, srnd(self), k, 0, 0, (f32)get_level(self) * 7.0f + 48.0f); }
        r = stat(self, D_003F8978) * 12.0f;
        FUN_001292c0(self->o, &pos, 500, 0, D_006C6850, 0, r + 24.0f, 4.0f);
        FUN_0015ead0(0, (f32)get_level(self) * 5.0f + 10.0f);
        mask = ((s64)0xB002 << 22) | 0x300;
        list.head = 0;
        FUN_00181bb8(&mask);
        FUN_00322348(&pos, r, 0, -1.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
        FUN_00181bd0();
        n = list.head;
        dmg = FUN_0019f790(self);
        for (; n; n = n->next) {
            Owner *t = n->obj;
            V3 *a = o_pos(t);
            V3 *b = o_pos(self->o);

            if (a->z < b->z + o_height(self->o) * 0.8f) {
                FUN_001acd30(t, self->o, self->st->name);
#ifdef __mips__
                FUN_00163408(t, self->o, dmg, dmg, 0x8000000, 0, 0, 0, 0);
#else
                FUN_00163408(dmg, dmg, t, self->o, 0x8000000, 0, 0, 0, 0);
#endif
            }
        }
        list_free(&list);
    }
    if (D_003F736C == self->tEnd) {
        VE *e = &((VE *)self->vt)[2];

        ((void (*)(void *))e->f)((char *)self + e->d);
    }
}
