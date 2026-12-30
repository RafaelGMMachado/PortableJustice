/* FUN_0023e238 (SpellMaceThrow): no quadro do golpe cria a maca (FUN_0027bd50) e a arremessa; depois
   procura um alvo no cone a frente, guarda a inclinacao da mira e gira o dono ate ele. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* Entrada de vtable do g++ 2.95: { delta, indice, funcao }. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 0x006];
    s32 pool;               /* 0x0A8 */
    s8 slot;                /* 0x0AC */
    char p0AD[0x260 - 0x0AD];
    char **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x6F8 - 0x3E0];
    char action[4];         /* 0x6F8 */
} Owner;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    s32 f4, f8;
    Owner *obj;             /* 0x0C */
} Node;

typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Forced { s32 n; } Forced;

/* Parte comum das magias (construtor FUN_0019f2c8). */
#define SPELL_BASE \
    s32 x00; \
    u32 seed;               /* 0x04 */ \
    s32 level;              /* 0x08 */ \
    Def *st;                /* 0x0C */ \
    Owner *o;               /* 0x10 */ \
    f32 x14;                /* 0x14 */ \
    s32 mode;               /* 0x18 */ \
    s32 x1C;                /* 0x1C */ \
    s32 x20;                /* 0x20 */ \
    s32 x24;                /* 0x24 */ \
    s32 end;                /* 0x28 */ \
    void *vt                /* 0x2C */

typedef struct MaceThrow {
    SPELL_BASE;
    s32 state;              /* 0x30 */
    s32 tThrow;             /* 0x34 */
    s32 tHit;               /* 0x38 */
    void *anim;             /* 0x3C */
    void *model;            /* 0x40 */
    void *tex;              /* 0x44 */
    void *target;           /* 0x48: handle */
    Mat34 mat;              /* 0x4C (translacao em 0x70) */
    f32 fade;               /* 0x7C */
    s32 trail;              /* 0x80 */
    s32 sound;              /* 0x84 */
    f32 aim;                /* 0x88: componente z da mira */
} MaceThrow;

extern Forced D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nivel do poder: o global de teste vale so de 1 a 5. */
static inline s32 get_level(MaceThrow *self)
{
    s32 n = self->level;

    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* Valor do poder no nivel atual. */
static inline f32 stat(MaceThrow *self, void *tbl)
{
    Info *info = &self->st->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)get_level(self)]);
}

static inline V3 *o_pos(Owner *o)
{
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* sorteio do proprio objeto (LCG), 0 a 1 */
static inline f32 srand01(MaceThrow *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

typedef struct Shot3 { f32 speed; } Shot3;

/* dados do projetil (campo 0x58 da maca) */
typedef struct ShotDef {
    s32 x00;
    Shot3 *move;            /* 0x04 */
    s32 flags;              /* 0x08 */
    s32 x0C, x10;
    s32 sound;              /* 0x14 */
} ShotDef;

typedef struct Shot {
    VE *vt;                 /* 0x00 */
    char p04[0x58 - 4];
    ShotDef *def;           /* 0x58 */
    char p5C[0xB4 - 0x5C];
    s16 life;               /* 0xB4 */
    char pB6[0xD0 - 0xB6];
} Shot;

extern char D_003DF9E0[];
extern char D_003F89A8[];

extern s32 FUN_00108860(void *, void *, s32, s32);
extern Mat34 FUN_0023ec70(MaceThrow *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017b380(s32);
extern Shot *ActorProjectile_construct_0027bd50(void *, Owner *, V3 *, V3 *, s32, char *);
extern f32 FUN_0019f790(MaceThrow *);
extern void FUN_0027d468(Shot *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
#ifdef __mips__
extern s32 FUN_0018de00(s32, s32, s32, s32, s32, s32, s32, f32);
#else
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
#endif
extern void FUN_0023ebb0(MaceThrow *);
extern void handle_set(void **, void *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, List *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern s16 FUN_00142d70(f32, f32);
extern s16 FUN_001440e0(s32, s32, f32, f32, f32);
extern void list_free_all(void *);
extern f32 sqrtf(f32);

static inline s32 o_yaw(Owner *o)
{
    VE *e = &o->vt[3];

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void o_set_yaw(Owner *o, s16 a)
{
    VE *e = &o->vt[4];

    ((void (*)(void *, s16))e->f)((char *)o + e->d, a);
}

static inline Owner *o_ctl(Owner *o)
{
    VE *e = &o->vt[36];

    return ((Owner *(*)(void *))e->f)((char *)o + e->d);
}

static inline s32 ctl_flags(Owner *c)
{
    VE *e = &c->vt[6];

    return ((s32 (*)(void *))e->f)((char *)c + e->d);
}

static inline Owner *o_anim(Owner *o)
{
    VE *e = &o->vt[39];

    return ((Owner *(*)(void *))e->f)((char *)o + e->d);
}

static inline void anim_set(Owner *c, s32 n)
{
    VE *e = &c->vt[9];

    ((void (*)(void *, s32))e->f)((char *)c + e->d, n);
}

static inline Owner *shot_body(Shot *s)
{
    VE *e = &s->vt[35];

    return ((Owner *(*)(void *))e->f)((char *)s + e->d);
}

void FUN_0023e238(MaceThrow *self)
{
    if (self->tHit && !FUN_00108860(&self->o->pool, self->anim, self->tHit, 1)) {
        f32 speed = 800.0f;
        { Mat34 m = FUN_0023ec70(self); self->mat = m; }
        {
        V3 pos;
        V3 dir;
        V3 vel;
        V3 cur;
        Shot *s;

        v3_set(&pos, self->mat.m[9], self->mat.m[10], self->mat.m[11]);
        {
            Owner *o = self->o;

            v3_set(&dir, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), self->aim);
        }
        s = ActorProjectile_construct_0027bd50(FUN_0017b380(0xD0), self->o, &pos, &dir, 0x39, D_003DF9E0);
        {
            Owner *b = shot_body(s);
            VE *e = &b->vt[6];
            char *t = (char *)b + e->d;
            V3 *out = &cur;
            Owner *c = shot_body(s);
            VE *g = &c->vt[5];

            ((void (*)(V3 *, void *))g->f)(out, (char *)c + g->d);
            v3_set(&vel, cur.x * speed, cur.y * speed, cur.z * speed);
            ((void (*)(void *, Shot *, V3 *))e->f)(t, s, &vel);
        }
        s->def->move->speed = speed;
        FUN_0027d468(s, FUN_0019f790(self));
        FUN_00188fd0(s, actor_get_flags(s) | ((s64)0x8000 << 20));
        s->def->sound = self->sound;
        s->life = 60;
#ifdef __mips__
        self->trail = FUN_0018de00(3, 500, 2, 0x37, 0xFF, 0, 0x64, 0.5f);
#else
        self->trail = FUN_0018de00(3, 500, 0.5f, 2, 0x37, 0xFF, 0, 0x64);
#endif
        FUN_0023ebb0(self);
        FUN_0023ebb0(self);
        if (srand01(self) < stat(self, D_003F89A8))
            s->def->flags |= 0x100;
        anim_set(o_anim(self->o), 8);
        handle_set(&self->target, s);
        self->tHit = 0;
        self->state = 1;
        }
    }
    {
        List list;
        V3 pos;

        {
            s64 mask = (((s64)0x8002 << 20) | 0x8080) << 2;

            list.head = 0;
            FUN_00181bb8(&mask);
        }
        pos = *o_pos(self->o);
#ifdef __mips__
        FUN_00322300(&pos, o_yaw(self->o), 300.0f, 75.0f, (s64)0x8000 << 21, &list, 0, 0.0f, 1);
#else
        FUN_00322300(&pos, o_yaw(self->o), (s64)0x8000 << 21, &list, 0, 1, 300.0f, 75.0f, 0.0f);
#endif
        if (list.head == 0) {
            pos = *o_pos(self->o);
#ifdef __mips__
            FUN_00322300(&pos, o_yaw(self->o), 300.0f, 75.0f, (s64)0x8000 << 18, &list, 0, 0.0f, 1);
#else
            FUN_00322300(&pos, o_yaw(self->o), (s64)0x8000 << 18, &list, 0, 1, 300.0f, 75.0f, 0.0f);
#endif
        }
        FUN_00181bd0();
        if (list.head != 0) {
            Owner *t = list.head->obj;
            V3 *a = o_pos(t);
            V3 *b = o_pos(self->o);
            f32 k;
            s32 yaw;
            s32 ang;

            v3_set(&pos, a->x - b->x, a->y - b->y, a->z - b->z);
            if (sqrtf(pos.x * pos.x + pos.y * pos.y) >= 36.0f) {
                V3 from;
                Mat34 m;
                V3 to;
                V3 d;

                m = FUN_0023ec70(self);
                v3_set(&from, m.m[9], m.m[10], m.m[11]);
                to = *o_pos(t);
                to.z += 26.400002f;
                v3_set(&d, to.x - from.x, to.y - from.y, to.z - from.z);
                self->aim = d.z / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            }
            k = 0.5f;
            yaw = o_yaw(self->o);
            ang = FUN_00142d70(pos.y, pos.x);
            if (ctl_flags(o_ctl(self->o)) & 1)
                k = 0.1f;
            o_set_yaw(self->o, FUN_001440e0(yaw, ang, k, -1.0f, -1.0f));
        }
        list_free_all(&list);
    }
}
