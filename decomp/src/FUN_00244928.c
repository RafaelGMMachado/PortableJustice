/* FUN_00244928 (SpellRapidFire): a cada tiro restante, no quadro certo, dispara um projetil na direcao do ator
   e recomeca a animacao; sem tiros, passa ao estado 3. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9090, 4");
asm(".extern D_003F909C, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;

typedef struct Parte { VEnt *vt; } Parte;

typedef struct Actor {
    VEnt *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x25A];
    void **names;           /* 0x260 */
    char p264[0x494];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Power { char name[0x48]; u8 character; } Power;
typedef struct Def { char p000[0x308]; Power info; } Def;

typedef struct Spell {      /* SpellRapidFire */
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 character;          /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    void *anim;             /* 0x38 */
    s32 shots;              /* 0x3C */
    f32 aimZ;               /* 0x40 */
} Spell;

typedef struct Params { f32 speed; f32 spread; } Params;

typedef struct Weapon {
    s32 f00;
    Params *params;         /* 0x04 */
    s32 f08;
    s32 f0C;
    s32 f10;
    f32 f14;
    f32 f18;
} Weapon;

typedef struct Proj {
    VEnt *vt;
    char p04[0x58 - 4];
    Weapon *weapon;         /* 0x58 */
} Proj;

typedef struct Forced { s32 n; } Forced;

typedef Parte *(*PFP)(void *);
typedef void (*PFVP)(void *, void *, V3 *);
typedef void (*PFR)(V3 *, void *);
typedef void *(*PFQ)(void *, void *);

extern s32 D_003F736C;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003E0278[], D_003E0288[], D_003E0298[], D_003F89A8[];
extern char *D_003F9090, *D_003F909C;

extern s32 FUN_001d2628(void *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001894d0(V3 *, Actor *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017b380(s32);
extern Proj *ActorProjectile_construct_0027c0a8(void *, void *, V3 *, s32, V3 *, void *, void *, s32, char *);
extern f32 FUN_0019f790(Spell *);
extern void FUN_0027d468(Proj *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern void *EffectFootShuffle_type(void);
extern void FUN_00137490(void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline V3 *v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
    return r;
}

static inline VEnt *vent(VEnt *vt, s32 off) { return (VEnt *)((char *)vt + off); }

static inline Parte *proj_parte(Proj *p)
{
    VEnt *e = vent(p->vt, 0x118);
    return ((PFP)e->f)((char *)p + e->d);
}

static inline Parte *actor_comp(Actor *o)
{
    VEnt *e = vent(o->vt, 0x150);
    return ((PFP)e->f)((char *)o + e->d);
}

/* this ajustado e entrada da vtable calculados antes do argumento (chamada virtual do g++) */
static inline void *comp_busca(Parte *c)
{
    VEnt *e = vent(c->vt, 0x20);
    return ((PFQ)e->f)((char *)c + e->d, EffectFootShuffle_type());
}

static inline u32 sorteia(Spell *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline f32 randf(Spell *self) { return (f32)(s32)sorteia(self) * 0.0000152587890625f; }

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Spell *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

void FUN_00244928(Spell *self)
{
    if (self->shots) {
        if (D_003F736C >= self->tEnd) {
            V3 pos;
            V3 dir;
            V3 vel;
            V3 tmp;
            void *m1, *m2;
            Proj *shot;

            FUN_001a43f8(lump_get_entry(*self->o->names, D_003F909C, 1), self->o, 1.0f);
            m1 = lump_get_entry(*self->o->names, D_003E0278, 1);
            m2 = lump_get_entry(*self->o->names, D_003E0288, 1);
            FUN_001894d0(&pos, self->o, 0x13);
            {
                Actor *o = self->o;
                f32 s = FUN_00142c98(o->yaw);
                f32 c = FUN_00142d50(o->yaw);

                v3_set(&dir, s, c, self->aimZ);
            }
            shot = ActorProjectile_construct_0027c0a8(FUN_0017b380(0xD0), self->o, &pos, -1, &dir, m1, m2, 0x37, D_003E0298);
            {
                Parte *q = proj_parte(shot);
                V3 *pt = &tmp;
                VEnt *e = vent(q->vt, 0x30);
                char *t = (char *)q + e->d;
                Parte *r = proj_parte(shot);
                VEnt *g = vent(r->vt, 0x28);

                ((PFR)g->f)(pt, (char *)r + g->d);
                ((PFVP)e->f)(t, shot, v3_scale(&vel, &tmp, 1100.0f));
            }
            shot->weapon->params->speed = 1100.0f;
            FUN_0027d468(shot, FUN_0019f790(self));
            FUN_00188fd0(shot, actor_get_flags(shot) | ((s64)0x8000 << 20));
            if (randf(self) < power_value(&self->def->info, D_003F89A8, D_003A9DE8[(u8)get_character(self)]))
                shot->weapon->f08 |= 0x100;
            if (self->shots >= 2)
                self->tEnd = D_003F736C + FUN_001f4ba0(self->o, 0, D_003F9090, 1, 0x806, 0, 0.05f);
            else
                self->tEnd = D_003F736C + FUN_001f4ba0(self->o, 0, D_003F9090, 0, 0x802, 0, 0.1f);
            self->shots--;
        }
    } else {
        void *res = comp_busca(actor_comp(self->o));
        if (res)
            FUN_00137490(res);
        self->state = 3;
    }
}
