/* FUN_00242338 (SpellBirdOfPrey): procura um alvo novo à frente quando não há um, ou quando o atual morreu. Nomes são hipóteses. */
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

typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Node { V3 pos; V3 vel; } Node;

/* corda (sistema de pontos) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    s32 f4;
    f32 len;                /* 0x08 */
    char p0C[8];
    Node *nodes;            /* 0x14 */
    V3 target;              /* 0x18 */
    s32 state;              /* 0x24 */
    char p28[0x58];
} Rope;

typedef struct SpellBirdOfPrey {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    Rope rope;              /* 0x34 */
    s32 end;                /* 0xB4 */
    void *anim;             /* 0xB8 */
    void *model;            /* 0xBC */
    void *tex;              /* 0xC0 */
    Actor *target;          /* 0xC4: handle */
    s32 trail;              /* 0xC8 */
} SpellBirdOfPrey;

typedef SpellBirdOfPrey Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_ang(void *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }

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

typedef struct Link { struct Link *next, *prev; char p8[4]; Actor *obj; } Link;
typedef struct List { Link *head; s32 pad[3]; } List;

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern s64 actor_get_flags(void *);
extern void list_free_all(List *);

static inline void l_free(List *l) { list_free_all(l); }

extern char D_003F8978[];
extern Actor *handle_target(Actor **);
#ifdef __mips__
extern void FUN_00322300(V3, f32, TargetMask, f32, f32, s64, List *, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern void handle_set(Actor **, Actor *);
static inline void h_set(Actor **h, Actor *o) { handle_set(h, o); }

void FUN_00242338(Self *self)
{
    Actor **h = &self->target;

    if (!*h || (actor_get_flags(handle_target(h)) & 0x800000)) {
        List list;
        V3 pos;
        s64 mask;
        Link *it;
        f32 range = stat(self, D_003F8978) * 12.0f;

        mask = ((s64)0xB002 << 22) | 0x300;
        list.head = 0;
        FUN_00181bb8(&mask);
        pos = *o_pos(self->o);
#ifdef __mips__
        FUN_00322300(pos, range, o_ang(self->o), 60.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 1);
#else
        FUN_00322300(BYREF_ARG(pos), o_ang(self->o), (s64)0x9000 << 21, &list, 0, 1, range, 60.0f, 0.0f);
#endif
        FUN_00181bd0();
        it = list.head;
        handle_set(h, 0);
        for (; it; it = it->next) {
            Actor *o = it->obj;

            if (actor_get_flags(o) & ((s64)0x8000 << 21)) {
                h_set(&self->target, o);
                break;
            }
        }
        {
            Actor **k = &self->target;

            if (!*k && list.head)
                h_set(k, list.head->obj);
        }
        l_free(&list);
    }
}
