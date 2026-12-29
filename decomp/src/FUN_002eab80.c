/* FUN_002eab80: construtor de um chefe: zera o estado, carrega os recursos, cria os dois objetos companheiros e liga três
 * sons em volta da posição. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Node { char p0[8]; char *vt; };
struct Mate { char *vt; char p4[0x164]; s32 f168, f16C, f170, f174; };
struct Self {
    char *vt;
    char p4[0x484];
    char *name;                                         /* 0x488 */
    s32 f48C, f490, f494;
    V3 pos;                                             /* 0x498 */
    V3 home;                                            /* 0x4A4 */
    f32 f4B0;
    s32 f4B4, f4B8, f4BC, f4C0, f4C4;
    f32 f4C8;
    s32 f4CC, f4D0, f4D4, f4D8, f4DC, f4E0, f4E4, f4E8, f4EC;
    struct Mate *mate[2];                               /* 0x4F0 */
    s32 f4F8, f4FC, f500, f504, f508, f50C, f510, f514, f518;
    V3 f51C, f528, f534, f540;
    s32 f54C, f550, f554, f558, f55C, f560, f564;
    V3 f568;
    s32 f574, f578;
    s32 voice[3];                                       /* 0x57C */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define VCALL(T, o, off, ...) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); \
    char *t_ = o_ + e_->d; ((T)e_->f)(t_, __VA_ARGS__); })
typedef void (*PFVF)(void *, f32);
typedef s32 (*PFIP)(void *, void *);

extern char D_003C4BF0[];
extern char D_003E8790[], D_003E87A0[], D_003E87B0[], D_003E87C0[], D_003E87D0[], D_003E87E0[], D_003E87F0[];
extern char D_003E8800[], D_003E8810[], D_003E8820[], D_003E8838[], D_003E8848[], D_003E8858[];
asm(".extern D_003F9BC8, 4");
extern char *D_003F9BC8;

extern void FUN_0012bbc0(f32, void *);
extern void FUN_0013bc30(void *, s32, s32, s32);
extern void lump_get(char *);
extern void *lump_get_entry(char *, char *, s32);
extern void *FUN_0017b380(s32);
extern void FUN_00181ce8(void *);
extern void FUN_00183178(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void GameObject_v16(void *, f32);
extern void FUN_001a36b8(s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern struct Mate *SimpleAnimatedObject_construct_002a3c38(void *, char *, char *, char *, char *, V3 *);
extern void FUN_002a45b8(void *, f32);
extern void ScriptActor_construct(void *, void *, V3 *, s16, s32);
extern void FUN_002cae10(void *, char *);
extern void FUN_002f1528(void *, s32);
extern void *EffectFireResistance_type(void);
extern struct Node *EffectFireResistance_construct(void *, void *);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3zero(V3 *v) { v3set(v, 0.0f, 0.0f, 0.0f); }
static inline s32 vask(void *o, s32 off, void *a) { struct VE *e = VENT(o, off); return ((PFIP)e->f)((char *)o + e->d, a); }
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

struct Self *boss_KillerFrost_construct(struct Self *self, void *owner, V3 *pos, s16 kind, s32 arg5)
{
    struct { V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; } l;
    void *snd;

    l.a = *pos;
    ScriptActor_construct(self, owner, &l.a, kind, arg5);
    self->name = D_003E8790;
    self->f48C = 0;
    self->vt = D_003C4BF0;
    self->f490 = 0;
    self->f494 = 0;
    v3zero(&self->pos);
    v3zero(&self->home);
    self->f4B0 = 250.0f;
    self->f4B4 = 0;
    self->f4B8 = 0;
    self->f4BC = 0;
    self->f4C0 = 0;
    self->f4C4 = 0;
    self->f4C8 = 1.0f;
    self->f4CC = 0;
    self->f4D0 = 0;
    self->f4D4 = 0;
    self->f4D8 = -1;
    self->f4DC = 0;
    self->f4E0 = 0;
    self->f4F8 = 0;
    self->f4FC = 1;
    self->f500 = 0;
    self->f504 = 0;
    self->f508 = 0;
    self->f50C = 0;
    self->f510 = 0;
    self->f514 = 0;
    v3zero(&self->f51C);
    v3zero(&self->f528);
    v3zero(&self->f534);
    v3zero(&self->f540);
    self->f54C = 1;
    self->f550 = 30;
    self->f554 = 0;
    self->f558 = 0;
    self->f55C = 0;
    self->f560 = 0;
    self->f564 = -600;
    v3zero(&self->f568);
    self->f574 = 0;
    self->f578 = -1;
    {
        V3 *p = &l.b;

        v3set(p, 3245.0f, -600.0f, 10.0f);
        self->home = *p;
    }
    self->pos = self->home;
    GameObject_v16(self, 1.2f);
    lump_get(D_003E87A0);
    lump_get(D_003E87B0);
    lump_get(D_003E87C0);
    lump_get(D_003E87D0);
    lump_get(D_003E87E0);
    FUN_002cae10(self, D_003E87F0);
    FUN_002f1528(self, 1);
    {
        void *m = FUN_0017b380(0x180);

        l.b = self->pos;
        self->mate[0] = SimpleAnimatedObject_construct_002a3c38(m, D_003E8790, D_003E8800, D_003E8810, D_003E8820, &l.b);
    }
    self->mate[0]->f168 = 0;
    self->mate[0]->f16C = 0;
    self->mate[0]->f170 = 1;
    FUN_00188fd0(self->mate[0], actor_get_flags(self->mate[0]) | 0x1600);
    FUN_00188fd0(self->mate[0], actor_get_flags(self->mate[0]) & ~0x2000);
    VCALL(PFVF, self->mate[0], 0x80, 1.25f);
    VCALL(PFVF, self->mate[0], 0x30, 55.0f);
    self->mate[0]->f174 = 0;
    attach(self->mate[0]);
    {
        void *m = FUN_0017b380(0x180);

        l.b = self->pos;
        self->mate[1] = SimpleAnimatedObject_construct_002a3c38(m, D_003E8790, D_003E8838, D_003E8848, D_003E8858, &l.b);
    }
    self->mate[1]->f168 = 0;
    self->mate[1]->f16C = 0;
    self->mate[1]->f170 = 1;
    FUN_00188fd0(self->mate[1], actor_get_flags(self->mate[1]) | 0x1600);
    VCALL(PFVF, self->mate[1], 0x80, 1.0f);
    VCALL(PFVF, self->mate[1], 0x30, 50.0f);
    FUN_002a45b8(self->mate[1], 500.0f);
    self->mate[1]->f174 = 1;
    attach(self->mate[1]);
    attach(self);
    FUN_0012bbc0(1.5f, self);
    self->f4E8 = 0;
    self->f4E4 = 0;
    FUN_0013bc30(self->mate[0], 1, 1, 1);
    FUN_0013bc30(self->mate[1], 1, 1, 1);
    FUN_0013bc30(self, 1, 1, 1);
    snd = lump_get_entry(D_003E8790, D_003F9BC8, 1);
    v3set(&l.c, 900.0f, 0.0f, 50.0f);
    v3add(&l.b, &self->pos, &l.c);
    self->voice[0] = FUN_001a4640(snd, &l.b, 1.0f);
    FUN_001a36b8(self->voice[0]);
    v3set(&l.d, 0.0f, -900.0f, 50.0f);
    v3add(&l.c, &self->pos, &l.d);
    l.b = l.c;
    self->voice[1] = FUN_001a4640(snd, &l.b, 1.0f);
    FUN_001a36b8(self->voice[1]);
    v3set(&l.e, -900.0f, 0.0f, 50.0f);
    v3add(&l.c, &self->pos, &l.e);
    l.b = l.c;
    self->voice[2] = FUN_001a4640(snd, &l.b, 1.0f);
    FUN_001a36b8(self->voice[2]);
    FUN_00181ce8(self);
    FUN_00183178(self);
    return self;
}
