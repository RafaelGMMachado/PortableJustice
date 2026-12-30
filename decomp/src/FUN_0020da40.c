/* Construtor do SpellTakeDown: base FUN_0019f2c8, procura um alvo no cone à frente do dono e começa a
 * animação de agarrar (ou a de errar). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

asm(".extern D_003F8B80, 4");
asm(".extern D_003F8B84, 4");
asm(".extern D_003F8B90, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 p4, p8;
    Actor *o;               /* 0x0C */
} Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Sheet;

typedef struct TakeDown {
    char p00[8];
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 event;              /* 0x38 */
    Handle target;          /* 0x3C */
    s32 held;               /* 0x40 */
    void *anim;             /* 0x44 */
} TakeDown;

typedef struct List { Node *head; s32 p4, p8; } List;

extern VE D_003B9718[];
extern s32 D_003F736C;
extern s32 D_003F8B80;
extern char *D_003F8B84;
extern char *D_003F8B90;
extern Handle D_003FBB98;

extern TakeDown *Spell_construct(TakeDown *, s32, Actor *, Sheet *, s32);
extern void handle_set(Handle *, Actor *);
#ifdef __mips__
extern void FUN_00322300(V3, s32, f32, f32, s64, List *, f32, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void list_free_all(List *);

static inline void h_init(Handle *h, Actor *o)
{
    h->p = 0;
    handle_set(h, o);
}

static inline s32 h_is(Handle *h, Actor *o)
{
    s32 r = 0;

    if ((!h->p && !o) || (h->p && h->p->o == o))
        r = 1;
    return r;
}

TakeDown *SpellTakeDown_construct(TakeDown *self, s16 yaw, V3 *pos, s32 a3, Actor *owner, Sheet *sheet)
{
    List list;
    V3 from;

    Spell_construct(self, a3, owner, sheet, 1);
    self->vt = D_003B9718;
    self->state = 0;
    self->tEnd = 0;
    self->event = 0;
    h_init(&self->target, 0);
    self->held = 0;
    self->anim = 0;
    D_003F8B80 = 0;
    list.head = 0;
    from = *pos;
#ifdef __mips__
    FUN_00322300(from, yaw, 36.0f, 90.0f, (s64)0x8000 << 21, &list, 0.0f, 0, 1);
#else
    FUN_00322300(BYREF_ARG(from), yaw, (s64)0x8000 << 21, &list, 0, 1, 36.0f, 90.0f, 0.0f);
#endif
    if (list.head && !h_is(&D_003FBB98, list.head->o)) {
        handle_set(&self->target, list.head->o);
        self->tEnd = D_003F736C + FUN_001f4ba0(owner, D_003F8B84, D_003F8B84, 1, 0x802, &self->anim, 0.02f);
        self->event = FUN_00108660(self->anim, 3, 0.15f);
    } else {
        handle_set(&self->target, 0);
        self->tEnd = D_003F736C + FUN_001f4ba0(owner, D_003F8B90, D_003F8B90, 1, 0x802, &self->anim, 0.02f);
    }
    list_free_all(&list);
    return self;
}
