/* Segundo estado do SpellTakeDown: aplica o dano a cada golpe da animação e, no fim dela ou sem alvo, passa
 * à animação de soltar. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8B8C, 4");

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

extern s32 D_003F736C;
extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern char *D_003F8B8C;
extern char D_003D8E50[];
extern V3 D_004D5838;

extern Actor *handle_target(Handle *);
extern s64 actor_get_flags(Actor *);
extern void FUN_001087f8(void *, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern f32 FUN_0020d9b8(void);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern f32 FUN_0019f790(TakeDown *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern s32 FUN_001acb98(Actor *, char *);
extern void FUN_001acd30(Actor *, Actor *, char *);
extern s32 FUN_00163408(f32, f32, Actor *, Actor *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00125130(Actor *, s32, s32, Actor *);

static inline s32 h_ok(Handle *h) { return h->p != 0; }

/* Nível do poder: o global de teste vale só de 1 a 5. */
static inline s32 level_of(s32 l)
{
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        return D_003F7F60;
    return l;
}

/* Valor do poder no nível atual. */
static inline f32 power(TakeDown *self, char *name)
{
    Info *i = &self->sheet->info;

    return FUN_001ac028(0, i->kind, i, name, D_003A9DE8[(u8)level_of(self->level)]);
}

void FUN_0020e1f0(TakeDown *self)
{
    if (D_003F736C >= self->tEnd || !h_ok(&self->target)
        || (actor_get_flags(handle_target(&self->target)) & 0x800000)) {
        if (self->event) {
            FUN_001087f8(self->anim, self->event);
            self->event = 0;
        }
        self->tEnd = D_003F736C + FUN_001f4ba0(self->owner, D_003F8B8C, D_003F8B8C, 1, 0x802, &self->anim, 0.02f);
        self->state = 2;
    }
    if (self->event && !FUN_00108860(self->owner->pool, self->anim, self->event, 1)) {
        f32 t = FUN_0020d9b8();

        if (self->target.p) {
            f32 lo = FUN_0019f790(self);
            s32 kind = 0x21;
            f32 hi = lo + lo * power(self, D_003D8E50);

            if (FUN_001acb98(self->owner, self->sheet->name))
                kind = 0x121;
            FUN_001acd30(handle_target(&self->target), self->owner, self->sheet->name);
            FUN_00163408(lo, hi, handle_target(&self->target), self->owner, kind, 0, 0, 0, &D_004D5838);
            {
                Actor *o = self->owner;
                s32 which = 1;

                if (t == 0.083333336f)
                    which = 0;
                FUN_00125130(o, which, 0, 0);
            }
        }
        self->event = FUN_00108660(self->anim, 3, t);
    }
}
