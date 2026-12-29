/* FUN_0021ad00 (SpellMindBomb): quadro da magia: carrega a bomba na mao, solta particulas em volta dela e, no evento da
 * animacao de soltar, explode. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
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
typedef struct Sys { s32 on; s32 id; } Sys;
typedef struct SpellMindBomb {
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
    s32 len;                /* 0x30 */
    Sys sys;                /* 0x34: sistema de particulas */
    char mat[0x30];         /* 0x3C */
    s32 ev;                 /* 0x6C */
    void *anim;             /* 0x70 */
    s32 started;            /* 0x74 */
    s32 release;            /* 0x78 */
    s32 done;               /* 0x7C */
} SpellMindBomb;
typedef SpellMindBomb Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003DCC00[], D_003DCC18[], D_003DCC30[], D_003DCC48[], D_003DCC60[], D_003F8980[], D_006C5698[];

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern s32 D_003F6DEC;
extern s32 D_003FAC0C;
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void FUN_001292c0(void *, V3 *, s32, s32, void *, s32, f32, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ae58(s32);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_0021b390(Self *);
extern s32 lib_fixunssfsi(f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 * (*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((void * (*)(void *))e->f)((char *)o + e->d); }
/* metodo virtual 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}
/* sorteio com a semente da propria magia */
static inline s32 irand(Self *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}
static inline f32 frand(Self *r) { return irand(r) * (1.0f / 65536.0f); }
/* Ponto sorteado dentro da esfera de raio 1. */
static inline void sphere(V3 *out, V3 *v, Self *r)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * frand(r) - 1.0f;
        v->y = 2.0f * frand(r) - 1.0f;
        v->z = 2.0f * frand(r) - 1.0f;
    } while (1.0f < v->x * v->x + v->y * v->y + v->z * v->z);
    *out = *v;
}
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
/* Valor da magia no nivel atual. */
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline void sys_start(Sys *s) { if (!s->on) { s->id = FUN_0018ac88(); s->on = 1; } }
static inline void sys_stop(Sys *s) { FUN_0018ae58(s->id); s->on = 0; s->id = 0; }

void SpellMindBomb_v4(SpellMindBomb *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 v;
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    s32 i;

    if (!self->started && (self->o->pool.flags & 0x80)) {
        void *snd;

        self->anim = lump_get_entry(self->o->names[0], self->o->f3DC ? D_003DCC00 : D_003DCC18, 1);
        if (self->anim)
            FUN_00106a88(0.0f, &self->o->pool, self->anim, 0x806);
        snd = lump_get_entry(self->o->names[0], D_003DCC30, 1);
        v = *o_pos(self->o);
        FUN_001a4640(snd, &v, 1.0f);
        self->started = 1;
    }
    v3_set(&v, 0.0f, 0.0f, 0.0f);
    {
        void *m = m_10(o_138(self->o));

        t20 = *o_pos(self->o);
        FUN_0017e2c0(m, &t20, o_yaw(self->o), &self->o->pool, 9, &v, 0, 1.0f);
    }
    if (self->started && !self->done) {
        sys_start(&self->sys);
        v3_set(&t20, 0.0f, 0.0f, 0.0f);
        t20.x = FUN_00142c98(o_yaw(self->o));
        t20.y = FUN_00142d50(o_yaw(self->o));
        v.z -= 5.0f;
        v3_norm(&t30, &t20);
        for (i = 0; i < 10; i++) {
            sphere(&t40, &t50, self);
            v3_add3(&t30, &v, &t40);
            face_sprite_add(BYREF_ARG(t30), 0.0f, 7000.0f, 0x85, 0x38, 0x9C, 0x3C, D_003FAC0C, 0, 2);
        }
    }
    if (self->release && (self->o->pool.flags & 0x80) && self->ev == D_003F6DEC) {
        sys_stop(&self->sys);
        spell_end(self);
    }
    if (!self->release && (self->o->pool.flags & 0x80)) {
        self->anim = lump_get_entry(self->o->names[0], self->o->f3DC ? D_003DCC48 : D_003DCC60, 1);
        if (self->anim)
            FUN_00106938(&self->o->pool, self->anim, 0x806, 0.1f, 0.1f);
        self->ev = FUN_00108660(self->anim, 1, ((f32)FUN_001085f8(self->anim) * 0.1f + 0.5f) * (1.0f / 60.0f));
        self->release = 1;
    }
    if (self->release) {
        s32 ev = self->ev;
        s32 none = D_003F6DEC;

        if (ev != none && !FUN_00108860(&self->o->pool, self->anim, ev, 1)) {
            Owner *o;
            f32 r;

            FUN_0021b390(self);
            o = self->o;
            r = stat(self, D_003F8980) * 12.0f;
            FUN_001292c0(o, &v, 500, 0, D_006C5698, 0, r, 5.0f);
            self->ev = none;
            self->done = 1;
        }
    }
}
