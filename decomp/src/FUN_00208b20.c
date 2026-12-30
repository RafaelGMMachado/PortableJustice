/* FUN_00208b20 (SpellBatSwarm): procura um alvo vivo em volta do ponto do enxame, guarda-o em +0x50 e o devolve. Nomes
 * são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x3A4];
    s32 action;             /* 0x784 */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Handle { void *p; } Handle;

typedef struct SpellBatSwarm {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 time;               /* 0x34 */
    s32 limit;              /* 0x38 */
    s32 waves;              /* 0x3C */
    f32 radius;             /* 0x40 */
    f32 range;              /* 0x44 */
    s32 follow;             /* 0x48 */
    Handle swarm;           /* 0x4C */
    Handle target;          /* 0x50 */
    Handle shot;            /* 0x54 */
    V3 v58;                 /* 0x58 */
    V3 v64;                 /* 0x64 */
    V3 pos;                 /* 0x70 */
    void *anim;             /* 0x7C */
    s32 ev;                 /* 0x80 */
} SpellBatSwarm;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

typedef struct Node { struct Node *next, *prev; char p8[4]; void *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;

#ifdef __mips__
extern void FUN_00322300(V3, s32, f32, f32, f32, s64, List *, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern s64 actor_get_flags(void *);
extern void handle_set(Handle *, void *);
extern void list_free_all(List *);

static inline void l_free(List *l) { list_free_all(l); }

void *FUN_00208b20(SpellBatSwarm *self)
{
    List list;
    V3 p;
    Node *it;

    list.head = 0;
    p = self->pos;
#ifdef __mips__
    FUN_00322300(p, o_yaw(self->o), self->range * 1.5f, -1.0f, 0.0f, (s64)0x8000 << 21, &list, 0, 0);
#else
    FUN_00322300(BYREF_ARG(p), o_yaw(self->o), (s64)0x8000 << 21, &list, 0, 0, self->range * 1.5f, -1.0f, 0.0f);
#endif
    it = list.head;
    while (it) {
        void *t = it->obj;

        if (t && !(actor_get_flags(t) & ((s64)0x8000 << 24)) && !(actor_get_flags(t) & 0x40000000)
            && !(actor_get_flags(t) & 0x200)) {
            handle_set(&self->target, t);
            l_free(&list);
            return t;
        }
        it = it->next;
        /* sem código: um uso a mais de it, para ele ficar com s0 */
        asm("" : "=r"(it) : "0"(it));
    }
    l_free(&list);
    return 0;
}
