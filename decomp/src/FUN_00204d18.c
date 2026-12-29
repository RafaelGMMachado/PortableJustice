/* SpellBatarang: atualização por quadro; no quadro do arremesso dispara os batarangues em leque (o ângulo de
 * cada um depende do nível). O disparo segue a FUN_00235588. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[6];           /* 0x0A8 */
    u16 flags;              /* 0x0AE */
    char p0B0[0x1B0];
    void **names;           /* 0x260 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x308];
    Info info;              /* 0x308 */
} Sheet;

typedef struct Batarang {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    void *anim;             /* 0x30 */
    s32 event;              /* 0x34 */
} Batarang;

typedef struct Part { VE *vt; } Part;

typedef struct Params { f32 speed; f32 f4; f32 damage; f32 fC; } Params;

typedef struct Weapon {
    s32 f0;
    Params *params;         /* 0x04 */
    s32 flags;              /* 0x08 */
} Weapon;

typedef struct Shot {
    VE *vt;                 /* 0x00 */
    char p04[0x54];
    Weapon *weapon;         /* 0x58 */
    char p5C[0x64];
    s64 fC0;                /* 0xC0 */
} Shot;

extern struct { s32 n; } D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003DB928[], D_003DB938[], D_003DB948[], D_003DB958[];
extern char D_003D8E30[], D_003D8E40[], D_003F8970[], D_003F89A8[];

extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lump_get_entry(void *, char *, s32);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern void *FUN_0017b380(s32);
extern Shot *ActorProjectile_construct_0027c0a8(void *, Actor *, V3 *, s32, V3 *, void *, void *, s32, char *);
extern s32 FUN_001a43f8(void *, void *, f32);
extern f32 FUN_0019f790(Batarang *);
extern void FUN_0027d468(Shot *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

static inline V3 *o_pos(Actor *o) { VE *e = &o->vt[1]; return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = &o->vt[2]; return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = &o->vt[3]; return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = &o->vt[0x27]; return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline Part *s_part(Shot *o) { VE *e = &o->vt[0x23]; return ((Part *(*)(void *))e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 *v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
    return r;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }

/* sorteio de 0 a 1 com a semente do próprio poder */
static inline f32 frand(Batarang *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

/* Nível do poder: o global de teste vale só de 1 a 5. As duas formas (variável e retorno antecipado) dão o
 * mesmo valor; o original usa movz na primeira consulta e movn nas outras. */
static inline s32 level_or(s32 l)
{
    s32 r = l;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        r = D_003F7F60.n;
    return r;
}

static inline s32 level_of(s32 l)
{
    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

/* Valor do poder no nível atual. */
static inline f32 power(Batarang *self, char *name)
{
    Info *i = &self->sheet->info;

    return FUN_001ac028(0, i->kind, i, name, D_003A9DE8[(u8)level_of(self->level)]);
}

static inline void s_set_yaw(Shot *o, Actor *from)
{
    VE *e = &o->vt[4];
    char *t = (char *)o + e->d;

    ((void (*)(void *, s16))e->f)(t, o_yaw(from) - 0x5ACE);
}

/* ângulo do i-ésimo batarangue do leque, por nível */
static inline s32 fan_angle(s32 level, s32 i)
{
    s32 a = 0x3EFA;

    switch (level) {
    case 1:
        break;
    case 2:
        switch (i) {
        case 0: a = 0x35F1; break;
        case 1: a = 0x4803; break;
        }
        break;
    case 3:
        switch (i) {
        case 1: a = 0x2CE7; break;
        case 2: a = 0x510D; break;
        }
        break;
    case 4:
        switch (i) {
        case 0: a = 0x38F4; break;
        case 1: a = 0x4500; break;
        case 2: a = 0x2CE7; break;
        case 3: a = 0x510D; break;
        }
        break;
    case 5:
        switch (i) {
        case 1: a = 0x35F1; break;
        case 2: a = 0x4803; break;
        case 3: a = 0x23DE; break;
        case 4: a = 0x5A16; break;
        }
        break;
    }
    return a;
}

void SpellBatarang_v4(Batarang *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 org;
    V3 fwd;
    V3 right;
    V3 dir;
    /* temporários do C++, reusados como no original */
    V3 t60;
    V3 t70;
    V3 t80;
    V3 t90;
    s32 one = 1;
    s32 lv = level_or(self->level);
    s32 level = *imax(&one, &lv);
    s32 i;

    v3_set(&org, 0.0f, 0.0f, 0.0f);
    {
        void *bones = m_10(o_138(self->owner));

        fwd = *o_pos(self->owner);
        FUN_0017e2c0(bones, BYREF_ARG(fwd), o_yaw(self->owner), self->owner->pool, 0, &org, 0, 1.0f);
    }
    if (self->event && !FUN_00108860(self->owner->pool, self->anim, self->event, 1)) {
        void *r1;
        void *r2;
        s32 n;

        self->event = 0;
        {
            f32 s = FUN_00142c98(o_yaw(self->owner));
            f32 c = FUN_00142d50(o_yaw(self->owner));

            v3_set(&fwd, s, c, 0.0f);
            v3_set(&right, c, -s, 0.0f);
        }
        r1 = lump_get_entry(self->owner->names[0], D_003DB928, 1);
        r2 = lump_get_entry(self->owner->names[0], D_003DB938, 1);
        n = (s32)power(self, D_003D8E40);
        for (i = 0; i < n; i++) {
            Shot *shot;
            f32 speed;
            s32 a = fan_angle(level, i);
            f32 s;
            f32 c;

            s = FUN_00142c98(a);
            t70 = right;
            v3_mul(&t60, &t70, s);
            c = FUN_00142d50(a);
            t90 = fwd;
            v3_mul(&t80, &t90, c);
            v3_add(&dir, &t60, &t80);
            shot = ActorProjectile_construct_0027c0a8(FUN_0017b380(0xD0), self->owner, &org, 0, &dir, r1, r2, 0x31, D_003DB948);
            FUN_001a43f8(lump_get_entry(self->owner->names[0], D_003DB958, 1), shot, 1.0f);
            s_set_yaw(shot, self->owner);
            speed = power(self, D_003F8970);
            {
                Part *q = s_part(shot);
                V3 *pt = &t70;
                VE *e = &q->vt[6];
                char *t = (char *)q + e->d;
                Part *r = s_part(shot);
                VE *g = &r->vt[5];

                ((void (*)(V3 *, void *))g->f)(pt, (char *)r + g->d);
                ((void (*)(void *, void *, V3 *))e->f)(t, shot, v3_mul(&t60, &t70, speed));
            }
            {
                Params *p = shot->weapon->params;

                p->speed = fmax_s(power(self, D_003F8970), 550.0f);
            }
            {
                Params *p = shot->weapon->params;

                p->fC = power(self, D_003D8E30);
            }
            shot->fC0 |= (s64)0x8000 << 20;
            if (frand(self) < power(self, D_003F89A8))
                shot->weapon->flags |= 0x100;
            FUN_0027d468(shot, FUN_0019f790(self));
            FUN_00188fd0(shot, (actor_get_flags(shot) & ~((s64)0xF000 << 21)) | ((s64)0x8000 << 20));
        }
    }
    if (self->owner->flags & 0x80)
        ((void (*)(void *))self->vt[2].f)((char *)self + self->vt[2].d);
}
