/* FUN_002c4c18: construtor de um chefe: zera o estado, cria o companheiro e o emissor e liga o ouvinte do objeto
 * (irmao de FUN_002eab80). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Node { char p0[8]; char *vt; };
struct Mate { char *vt; char p4[0x164]; s32 f168; };
typedef struct H { void *p; } H;
typedef struct Par { V3 v[2]; } Par;
struct Game { char p0[0xF8]; s32 fF8; };
struct Self {
    char *vt;
    char p4[4];
    f32 f8;
    char pC[0x47C];
    char *tela;                 /* 0x488 */
    V3 pos;                     /* 0x48C */
    V3 v498;                    /* 0x498 */
    V3 v4A4;                    /* 0x4A4 */
    s32 f4B0, f4B4, f4B8, f4BC, f4C0, f4C4, f4C8;
    f32 f4CC;                   /* 0x4CC */
    s32 f4D0;
    char p4D4[4];
    s32 f4D8, f4DC, f4E0, f4E4;
    struct Mate *emissor;       /* 0x4E8 */
    char p4EC[0xC];
    s32 f4F8;
    H alvos[6];                 /* 0x4FC */
    char p514[0x18];
    Par pares[6];               /* 0x52C */
    s32 f5BC, f5C0, f5C4, f5C8, f5CC, f5D0, f5D4;
    s16 f5D8;
    s16 p5DA;
    s32 f5DC;
    char p5E0[8];
    V3 v5E8[2];                 /* 0x5E8 */
    V3 v600[2];                 /* 0x600 */
    struct Mate *mate;          /* 0x618 */
    s32 f61C, f620, f624, f628;
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef void (*PFVF)(void *, f32);
typedef s32 (*PFIP)(void *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vask(void *o, s32 off, void *a) { struct VE *e = VENT(o, off); return ((PFIP)e->f)((char *)o + e->d, a); }

extern char D_003C3C30[];
extern char D_003E6BF8[], D_003E6C08[], D_003E6C18[], D_003E6C28[], D_003E6C38[];
extern struct Game *D_003FABF8;

extern void ScriptActor_construct(void *, void *, V3 *, s16, s32);
extern void handle_set(H *, void *);
extern void *FUN_0017c778(s32);
extern char *boss_BigBrainiacBehavior_construct(void *, void *);
extern void GameObject_v2(void *, V3 *);
extern void FUN_002cae10(void *, char *);
extern void GameObject_v6(void *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *FUN_0017b380(s32);
extern struct Mate *SimpleAnimatedObject_construct_002a3c38(void *, char *, char *, char *, char *, V3 *);
extern void FUN_00127298(void *);
extern void FUN_0013bc30(void *, s32, s32, s32);
extern void FUN_00121e00(void *);
extern struct Mate *PlanerForceField_construct_002a79c8(void *, void *, V3 *, s32, s32, s32, f32, f32, f32);
extern void *EffectFireResistance_type(void);
extern struct Node *EffectFireResistance_construct(void *, void *);
extern void FUN_00181ce8(void *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3zero(V3 *v) { v3set(v, 0.0f, 0.0f, 0.0f); }
static inline void par_init(Par *p)
{
    V3 *v = p->v;
    s32 i;

    for (i = 1; i != -1; i--) {
        v3zero(v);
        v++;
    }
}
static inline void attach(void *o)
{
    struct Node *n = 0;
    char *c = vget(o, 0x150);
    struct VE *e = VENT(c, 0x20);

    c += e->d;
    if (!((PFIP)e->f)(c, EffectFireResistance_type())) {
        n = EffectFireResistance_construct(FUN_0017b380(0xC), o);
        if (vask(vget(o, 0x150), 0x10, n))
            return;
    }
    if (n) {
        struct VE *f = (struct VE *)(n->vt + 0xA8);

        ((PFII)f->f)((char *)n + f->d, 3);
    }
}

struct Self *boss_BigBrainiac_construct(struct Self *self, void *owner, V3 *pos, s16 kind, s32 arg5)
{
    struct { V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; } l;

    l.a = *pos;
    ScriptActor_construct(self, owner, &l.a, kind, arg5);
    self->vt = D_003C3C30;
    v3zero(&self->pos);
    v3zero(&self->v498);
    v3zero(&self->v4A4);
    self->f4CC = 450.0f;
    self->f4B0 = 0;
    self->f4B4 = 0;
    self->f4B8 = 0;
    self->f4BC = 0;
    self->f4C0 = 0;
    self->f4C4 = 0;
    self->f4C8 = 0;
    self->f4D0 = 0;
    self->f4F8 = 0;
    {
        H *h = self->alvos;
        s32 i;

        for (i = 5; i != -1; i--) {
            h->p = 0;
            handle_set(h++, 0);
        }
    }
    {
        Par *p = self->pares;
        s32 i;

        for (i = 5; i != -1; i--) {
            par_init(p);
            p++;
        }
    }
    self->f5D0 = 0xB4;
    self->f5D4 = 0xF0;
    self->f5BC = 0;
    self->f5C0 = 0;
    self->f5C4 = 0;
    self->f5C8 = 0;
    self->f5CC = 0;
    self->f5D8 = 0;
    self->f5DC = 0;
    {
        V3 *v = self->v5E8;
        s32 i;

        for (i = 1; i != -1; i--) {
            v3zero(v);
            v++;
        }
    }
    {
        V3 *v = self->v600;
        s32 i;

        for (i = 1; i != -1; i--) {
            v3zero(v);
            v++;
        }
    }
    self->mate = 0;
    self->f61C = 0;
    self->f620 = 0;
    self->f624 = 0;
    self->f628 = -1;
    self->tela = boss_BigBrainiacBehavior_construct(FUN_0017c778(0x2E0), self);
    v3set(&l.b, 0.0f, 1150.0f, 0.0f);
    self->pos = l.b;
    GameObject_v2(self, &self->pos);
    self->f4E0 = 0;
    self->f4DC = 0;
    self->f4D8 = 0;
    self->f4E4 = 0;
    FUN_002cae10(self, D_003E6BF8);
    GameObject_v6(self, self->f8 + self->f8);
    FUN_00188fd0(self, actor_get_flags(self) | 0x8000000800LL);
    {
        void *m;

        v3set(&l.b, 205.0f, 1315.0f, 67.0f);
        m = FUN_0017b380(0x180);
        self->mate = SimpleAnimatedObject_construct_002a3c38(m, D_003E6C08, D_003E6C18, D_003E6C28, D_003E6C38, &l.b);
    }
    self->mate->f168 = 0;
    FUN_00188fd0(self->mate, actor_get_flags(self->mate) | 0x1200);
    FUN_00127298(self->mate);
    FUN_0013bc30(self, 1, 1, 1);
    FUN_00121e00(self);
    {
        void *m;

        v3set(&l.c, 0.0f, 1495.0f, 0.0f);
        m = FUN_0017b380(0x78);
        self->emissor = PlanerForceField_construct_002a79c8(m, 0, &l.c, 0, -1, 1, 415.0f, 415.0f, 415.0f);
    }
    FUN_00188fd0(self->emissor, actor_get_flags(self->emissor) & ~0x2000);
    FUN_00188fd0(self->emissor, actor_get_flags(self->emissor) | 0x1000000000LL);
    {
        void *o = self->emissor;
        struct VE *e = VENT(o, 0x30);

        ((PFVF)e->f)((char *)o + e->d, 415.0f);
    }
    attach(self);
    D_003FABF8->fF8 = 1;
    FUN_00181ce8(self);
    return self;
}
