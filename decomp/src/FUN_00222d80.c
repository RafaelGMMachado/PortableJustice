/* FUN_00222d80: estado 1 do SpellMirrorImage: afasta cada copia do dono (movendo o proprio dono e voltando) e
   solta faiscas em volta dela. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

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
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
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

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline f32 o_38(void *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }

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

extern s32 D_003F736C;
extern V3 D_004D5838;
extern V3 D_006C5AB8[];
extern char D_006C5AE8[], D_006C5B40[];

extern void FUN_00186828(Owner *, V3 *, void *, s32, s32, s32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void o_setpos(void *o, V3 *p)
{
    VE *e = VENT(o, 0x10);

    ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p);
}

/* lugar da copia i */
static inline V3 *copy_pos(Spell *s, s32 i) { return &s->pos[i]; }

void FUN_00222d80(Spell *self)
{
    V3 home;
    V3 t10;
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    s32 i, j;

    if (D_003F736C >= self->time - 1) {
        if (!self->obj->f3DC)
            self->f24 = 10;
        self->state = 2;
        return;
    }
    home = *o_pos(self->obj);
    for (i = 0; i < self->n; i++) {
        o_setpos(self->obj, copy_pos(self, i));
        v3_mul(&t20, &D_006C5AB8[i], 60.0f);
        v3_mul(&t10, &t20, 2.0f);
        FUN_00186828(self->obj, &t10, 0, 0, 0, 0);
        *(self->pos + i) = *o_pos(self->obj);
        for (j = 0; j < 15; j++) {
            V3 *p;

            t10 = self->pos[i];
            t10.z += o_38(self->obj) * frand(self);
            v3_rand(&t50);
            p = &t50;
            v3_scale(p, rsqrtf(v3_dot(&t50, &t50)));
            t40 = *p;
            v3_mul(&t30, &t40, 10.0f);
            v3_add(&t10, &t10, &t30);
            if (j % 5)
                particle_add(D_006C5AE8, &t10, &D_004D5838, 0.0f);
            else
                particle_add(D_006C5B40, &t10, &D_004D5838, 0.0f);
        }
    }
    o_setpos(self->obj, &home);
}
