/* SpellBlowBackBreath: atualização por quadro do sopro: liga a animação e os sons, refaz o cone a partir do
 * osso, empurra o dono e, a cada 20 quadros, atinge quem está dentro. Irmã da FUN_001fc208. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8AA8, 4");
asm(".extern D_003F8AAC, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Mat34 { f32 m[12]; } Mat34;

/* Objeto preso ao dono (carona, corda...): só o empurrão interessa aqui. */
typedef struct Ctrl {
    char p000[0x300];
    Mat34 mat;              /* 0x300 */
    char p330[0x60];
    V3 push;                /* 0x390 */
} Ctrl;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x26];
    s32 id;                 /* 0x02C */
    char p030[0x78];
    char pool[4];           /* 0x0A8 */
    s8 fAC;                 /* 0x0AC */
    char p0AD[0x1B3];
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 x3DC;               /* 0x3DC */
    char p3E0[0xBC];
    Ctrl *ctrl;             /* 0x49C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Sheet;

typedef struct Breath {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    Actor *actor;           /* 0x30 */
    V3 org;                 /* 0x34 */
    f32 len;                /* 0x40 */
    f32 reach;              /* 0x44 */
    V3 axis;                /* 0x48 */
    V3 side;                /* 0x54 */
    V3 side2;               /* 0x60 */
    V3 up;                  /* 0x6C */
    s32 tStart;             /* 0x78 */
    s32 tAnim;              /* 0x7C */
    s32 tEnd;               /* 0x80 */
    s32 snd;                /* 0x84 */
} Breath;

typedef struct Node {
    struct Node *next;
    s32 p4, p8;
    Actor *o;               /* 0x0C */
} Node;

typedef struct List { Node *head; s32 p4, p8; } List;

/* No original os vetores e a lista ocupam o mesmo espaço da pilha. */
typedef union Slot { V3 a; List list; } Slot;

extern s32 D_003F736C;
extern s32 D_003F7F60;
extern s64 D_003F7D88;
extern struct { char *s; } D_003F8AA8;
extern struct { char *s; } D_003F8AAC;
extern char D_003DABD8[], D_003DAC08[], D_003DAC20[], D_003DAAC0[];

extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_00137280(void *, s32, s32, f32);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void FUN_001f9e40(Breath *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00142930(Mat34 *, Mat34 *);
extern void FUN_001427d0(V3 *, Mat34 *, V3 *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_001f49c0(Actor *, V3 *, V3 *, V3 *, V3 *, s64, List *, f32, f32);
extern void debug_print(s32, char *, ...);
extern void list_free_all(List *);
extern s32 FUN_0019f710(Breath *, s32);

static inline V3 *o_pos(Actor *o) { VE *e = &o->vt[1]; return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = &o->vt[2]; return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = &o->vt[3]; return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = &o->vt[0x27]; return ((Actor *(*)(void *))e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Nível do poder: o global de teste vale só de 1 a 5. */
static inline s32 level_of(s32 l)
{
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        return D_003F7F60;
    return l;
}

static inline void v3_neg(V3 *r, V3 *a)
{
    v3_set(r, -a->x, -a->y, -a->z);
}

static inline void list_free(List *l) { list_free_all(l); }

void SpellBlowBackBreath_v4(Breath *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    Slot u;
    V3 dir;
    Mat34 m;
    s64 mask;

    if (D_003F736C == self->tAnim) {
        FUN_001f4ba0(self->actor, D_003DABD8, D_003DAC08, 1, 0x806, 0, 0.2f);
        FUN_001a43f8(lump_get_entry(self->owner->names[0], D_003F8AA8.s, 1), self->owner, 1.0f);
        self->snd = FUN_001a43f8(lump_get_entry(self->owner->names[0], D_003F8AAC.s, 1), self->owner, 1.0f);
        FUN_001a36b8(self->snd);
        if (!self->actor->x3DC) {
            void *r = lump_get_entry(self->actor->names[0], D_003DAC20, 1);

            FUN_00106a88(0.1f, self->actor->pool, r, 0x3801);
            FUN_00137280(self->actor, self->actor->fAC - 2, 0, 0.1f);
        }
    }
    if (D_003F736C < self->tStart)
        return;
    {
        void *bones = m_10(o_138(self->actor));

        u.a = *o_pos(self->actor);
        FUN_0017e2c0(bones, BYREF_ARG(u.a), o_yaw(self->actor), self->actor->pool, 8, &self->org, 0, 1.0f);
    }
    {
        VE *e = &self->vt[7];

        self->len = ((f32 (*)(void *, V3 *, V3 *, V3 *, V3 *))e->f)((char *)self + e->d, &self->org, &self->axis,
                                                                   &self->side, &self->side2);
    }
    FUN_001f9e40(self);
    if (!self->owner->x3DC && self->owner->ctrl) {
        Actor *o = self->owner;
        f32 s = FUN_00142c98(o->yaw);

        v3_set(&dir, s, FUN_00142d50(o->yaw), 0.0f);
        v3_neg(&u.a, &dir);
        m = self->owner->ctrl->mat;
        FUN_00142930(&m, &m);
        FUN_001427d0(&u.a, &m, &u.a);
        self->owner->ctrl->push = u.a;
    }
    if (D_003F736C % 20 == 0) {
        f32 angle = (f32)level_of(self->level) * 6.0f + 50.0f - 1.0f;
        Node *n;

        mask = D_003F7D88 | ((s64)0x8000 << 22);
        FUN_00181bb8(&mask);
        u.list.head = 0;
        FUN_001f49c0(self->actor, &self->axis, &self->side, &self->side2, &self->up, (s64)0x9000 << 21, &u.list,
                     self->reach, angle);
        FUN_00181bd0();
        for (n = u.list.head; n; n = n->next) {
            Actor *t = n->o;
            VE *e;

            debug_print(0x800000, D_003DAAC0, t->id, t, D_003F736C);
            e = &self->vt[8];
            ((void (*)(void *, s32, Actor *))e->f)((char *)self + e->d, 2, t);
        }
        list_free(&u.list);
    }
    FUN_0019f710(self, 100);
}
