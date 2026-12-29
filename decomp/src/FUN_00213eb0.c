/* FUN_00213eb0: aplica o dano do golpe em quem foi tocado e no alvo guardado (empurrando-o). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

typedef struct Hit {
    s32 f00;
    s32 flags;          /* +0x04 */
    Handle target;      /* +0x08 */
} Hit;

typedef struct Power { char name[0x48]; u8 character; } Power;
typedef struct Def { char p000[0x308]; Power info; } Def;
typedef struct Move {
    char p00[8];
    s32 character;      /* +0x08 */
    Def *def;           /* +0x0C */
    char p10[0x1C];
    VEnt *vt;           /* +0x2C */
} Move;

/* D_003FB380: dono do golpe e os dois danos por segundo */
typedef struct Config { Handle owner; f32 touch; f32 dps; } Config;
typedef struct Forced { s32 n; } Forced;

typedef Obj *(*PFO)(void *);
typedef void (*PFVR)(V3 *, void *);
typedef void (*PFVP)(void *, void *, V3 *);

asm(".extern D_003F8BD8, 4");
extern Handle D_003FB380;
extern f32 D_003FB384;
extern f32 D_003FB388;
extern Move *D_003F8BD8;
extern Forced D_003F7F60;
extern struct { u32 s; } D_003F7278;
extern char *D_003A9DE8[];
extern char D_003F89A8[];

extern Obj *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline V3 *v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); return r; }

static inline s32 hvalid(Handle *h) { return h->p != 0; }

static inline Obj *vget(Obj *o, s32 n)
{
    VEnt *e = &o->vt[n];
    return ((PFO)e->f)((char *)o + e->d);
}

static inline void vmove(Move *m, s32 n)
{
    VEnt *e = &m->vt[n];
    ((PFO)e->f)((char *)m + e->d);
}

static inline void vvel(Obj *o, V3 *out)
{
    VEnt *e = &o->vt[5];
    ((PFVR)e->f)(out, (char *)o + e->d);
}

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline f32 frand(void) { return (f32)(s32)rnd() * 0.000015258789f; }

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Move *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

s32 FUN_00213eb0(Obj *self, Hit *hit)
{
    Handle *h;

    if ((hit->flags & 1) || hvalid(&hit->target)) {
        Obj *who = handle_target(&D_003FB380);
        f32 dmg = D_003FB384 / 60.0f;

        FUN_00163408(dmg, dmg, self, who, 1, 0, 0, 0, 0);
    }
    h = &hit->target;
    if (hvalid(h)) {
        u32 kind;
        V3 vel;
        V3 sum;
        V3 cur;

        if (actor_get_flags(handle_target(h)) & 0x100000)
            return 0;
        kind = 0x40000001;
        vvel(vget(self, 35), &vel);
        v3_set(&vel, vel.x * 0.75f, vel.y * 0.75f, 0.0f);
        {
            Obj *q = vget(handle_target(h), 35);
            VEnt *e = &q->vt[6];
            char *t = (char *)q + e->d;
            Obj *who = handle_target(h);
            V3 *pt = &cur;

            vvel(vget(handle_target(h), 35), pt);
            ((PFVP)e->f)(t, who, v3_add(&sum, &cur, &vel));
        }
        if (D_003F8BD8 && frand() < power_value(&D_003F8BD8->def->info, D_003F89A8, D_003A9DE8[(u8)get_character(D_003F8BD8)]))
            kind = 0x40000801;
        {
            Obj *who = handle_target(h);
            Obj *from = handle_target(&D_003FB380);
            f32 d = D_003FB388 / 60.0f;

            FUN_00163408(d, d, who, from, kind, 0, 0, 0, 0);
        }
    }
    if ((hit->flags & 1) && D_003F8BD8)
        vmove(D_003F8BD8, 2);
    return 0;
}
