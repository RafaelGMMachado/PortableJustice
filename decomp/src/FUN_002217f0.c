/* FUN_002217f0 (SpellHeal): estado 0: no evento da animacao cura quem esta no raio e passa ao estado 1; se o tempo
 * acabar antes, avisa e encerra. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Pool {
    char p00[6];
    u16 flags;              /* 0x06 */
} Pool;
typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    Pool pool;              /* 0x0A8 */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    s32 f3E0;               /* 0x3E0 */
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0x10];
    s32 f3F8;               /* 0x3F8 */
} Owner;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Node { struct Node *next; s32 f4, f8; Owner *obj; } Node;
typedef struct List { Node *head; } List;
typedef struct SpellHeal {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C: quadro inicial */
    s32 endAt;              /* 0x20: quadro final */
    char p24[8];
    VE *vt;                 /* 0x2C */
    List list;              /* 0x30 */
    s32 state;              /* 0x34 */
    s32 end;                /* 0x38 */
    s32 ev;                 /* 0x3C */
    s32 side;               /* 0x40 */
    void *anim;             /* 0x44 */
} SpellHeal;
typedef SpellHeal Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003DD420[];

extern CheatLevel D_003F7F60;
extern s32 D_003F736C;
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void FUN_002217f0(Self *);
extern void FUN_00221890(Self *);
extern void debug_print(s32, char *, ...);

/* metodo virtual 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

void FUN_002217f0(SpellHeal *self)
{
    if (self->ev && !FUN_00108860(&self->o->pool, self->anim, self->ev, 1)) {
        self->ev = 0;
        self->side ^= 1;
        FUN_00221890(self);
        self->state = 1;
    }
    if (D_003F736C > self->end) {
        debug_print(0x800, D_003DD420);
        spell_end(self);
    }
}
