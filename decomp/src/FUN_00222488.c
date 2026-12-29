/* FUN_00222488: atualiza o SpellMirrorImage: faiscas e estrelas em volta do dono, conforme o nivel, e o passo do
   estado atual. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

typedef struct Handle { void *p; } Handle;

typedef struct Star {
    V3 pos;                 /* 0x00 */
    void *tex;              /* 0x0C */
    f32 dz;                 /* 0x10 */
} Star;

/* SpellMirrorImage (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x004 */
    s32 level;              /* 0x008 */
    Def *def;               /* 0x00C */
    Owner *obj;             /* 0x010 */
    char p14[0x24 - 0x14];
    s32 f24;                /* 0x024 */
    s32 f28;
    VE *vt;                 /* 0x02C */
    s32 state;              /* 0x030 */
    s32 time;               /* 0x034 */
    V3 pos[4];              /* 0x038: lugar de cada copia */
    s32 n;                  /* 0x068 */
    Star star[10];          /* 0x06C */
    Handle h;               /* 0x134 */
    void *model;            /* 0x138 */
    void *anim;             /* 0x13C */
    void *act;              /* 0x140 */
} Spell;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline f32 o_38(void *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }

typedef struct Forced { s32 n; } Forced;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(Spell *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

#define VALUE(s, stat) power_value(&(s)->def->info, stat, D_003A9DE8[(u8)get_level(s)])

static inline s32 irand(Spell *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Spell *r) { return irand(r) * (1.0f / 65536.0f); }

extern struct { u32 seed; } D_003F7278;

static inline u32 girand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 gfrand(void) { return (f32)(s32)girand() * (1.0f / 65536.0f); }

extern s32 lib_fixunssfsi(f32);

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 rsqrtf(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v3_rand(V3 *v)
{
    v->x = 2.0f * gfrand() - 1.0f;
    v->y = 2.0f * gfrand() - 1.0f;
    v->z = 2.0f * gfrand() - 1.0f;
}

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

typedef struct V2 { f32 x, y; } V2;

typedef struct Actor {
    char p00[0x58];
    s32 age;                /* 0x58 */
} Actor;

extern s32 D_003F736C;
extern char D_006C5B98[], D_006C5BF0[], D_003DD5F0[];

extern void *handle_target(Handle *);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, void *, s32, s32);
extern void FUN_00222b70(Spell *);
extern void FUN_00222d80(Spell *);
extern void FUN_002231b0(Spell *);
extern void debug_print(s32, const char *, ...);

static inline void v2_rand(V2 *v)
{
    v->x = 2.0f * gfrand() - 1.0f;
    v->y = 2.0f * gfrand() - 1.0f;
}

static inline f32 v2_dot(V2 *a, V2 *b) { return a->x * b->x + a->y * b->y; }

static inline void v2_scale(V2 *v, f32 k) { v->x *= k; v->y *= k; }

static inline void v2_mul(V2 *r, V2 *a, f32 s) { r->x = a->x * s; r->y = a->y * s; }

void SpellMirrorImage_v4(Spell *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    Handle *h = &self->h;

    if (h->p) {
        Actor *o = handle_target(h);
        V3 at;
        V3 vel;
        union { V3 v; V2 d; } t30, t40;
        V3 t50;
        V2 t60;
        s32 i;

        v3_set(&at, 0.0f, 0.0f, 0.0f);
        v3_set(&vel, 0.0f, 0.0f, 0.0f);
        if (get_level(self) >= 3) {
            for (i = 0; i < 100; i++) {
                V3 *p;

                at = *o_pos(self->obj);
                at.z += frand(self) * o_38(self->obj);
                v3_rand(&t50);
                p = &t50;
                v3_scale(p, rsqrtf(v3_dot(&t50, &t50)));
                t40.v = *p;
                v3_mul(&t30.v, &t40.v, 40.0f);
                vel = t30.v;
                particle_add(D_006C5B98, &at, &vel, 0.0f);
            }
        }
        if (get_level(self) >= 4 && D_003F736C % 3 == 0) {
            V2 *p = &t60;

            v2_rand(&t60);
            v2_scale(p, rsqrtf(v2_dot(&t60, &t60)));
            t40.d = *p;
            v2_mul(&t30.d, &t40.d, 20.0f);
            at = *o_pos(self->obj);
            at.z += frand(self) * o_38(self->obj);
            at.x += t30.d.x;
            at.y += t30.d.y;
            t40.v.x = 0.0f;
            t40.v.y = 0.0f;
            t40.v.z = 60.0f;
            vel = t40.v;
            particle_add(D_006C5BF0, &at, &vel, 0.0f);
        }
        if (get_level(self) >= 5) {
            s32 a = 100;
            s32 j;

            if (o->age < 30)
                a = o->age * a / 30;
            for (j = 0; j < 10; j++) {
                t30.v = (self->star + j)->pos;
                face_sprite_add(&t30.v, 0.0f, 3500.0f, 128, 128, 128, a, self->star[j].tex, 0, 2);
                self->star[j].pos.z += self->star[j].dz;
            }
        }
    }
    switch (self->state) {
    case 0:
        FUN_00222b70(self);
        break;
    case 1:
        FUN_00222d80(self);
        break;
    case 2:
        FUN_002231b0(self);
        break;
    default: {
        VE *e = &self->vt[2];

        ((void (*)(void *))e->f)((char *)self + e->d);
        debug_print(0x800, D_003DD5F0);
        break;
    }
    }
}
