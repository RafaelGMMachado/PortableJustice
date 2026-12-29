/* FUN_002141d8 (SpellLassoSpin): prende o alvo e prepara o giro (ou recolhe a corda).
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8BC4, 4");
asm(".extern D_003F8BCC, 4");
asm(".extern D_003F8BD4, 4");
asm(".extern D_003F8BD8, 4");
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Part { V3 pos; V3 vel; } Part;
/* corda (curva de particulas) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    char p04[4];
    f32 len;                /* 0x08 */
    char p0C[8];
    struct Part *parts;     /* 0x14 */
    V3 end;                 /* 0x18 */
    char p24[0x38];
    f32 tail;               /* 0x5C */
    char p60[0x20];
} Rope;
typedef struct Ref { char p00[0xC]; struct Actor *obj; } Ref;
typedef struct Handle { Ref *p; } Handle;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x10C];       /* 0x0A8 */
    Ref *lock;              /* 0x1B4 */
    char p1B8[0xA8];
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    struct Rope *f4A0;      /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
    char p4D8[0x220];
    char f6F8[4];           /* 0x6F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellLassoSpin {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x14];
    s32 f28;                /* 0x28 */
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    f32 dist;               /* 0x4C */
    s32 speed;              /* 0x50 */
    s32 phase;              /* 0x54 */
    s32 yaw;                /* 0x58 */
    s32 sound;              /* 0x5C */
    Rope *held;             /* 0x60 */
    Rope a;                 /* 0x064 */
    Rope b;                 /* 0x0E4 */
    Rope c;                 /* 0x164 */
    Handle target;          /* 0x1E4 */
} SpellLassoSpin;
typedef SpellLassoSpin Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern f32 sqrtf(f32); /* FUN_0036e610 */
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00197608(Rope *, s32, V2 *, f32);
extern void FUN_00197400(Rope *);
extern void FUN_00196f30(Rope *, s32);
extern void FUN_001977c8(Rope *, f32);
extern Actor *handle_target(Handle *);
extern s32 FUN_00186828(Actor *, V3 *, Actor *, s32, void *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_00213eb0(void);
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_rad(Actor *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *m_38(Actor *o) { VE *e = VENT(o, 0x38); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 m_58(Actor *o) { VE *e = VENT(o, 0x58); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_118(Actor *o) { VE *e = VENT(o, 0x118); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_120(Actor *o) { VE *e = VENT(o, 0x120); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_140(Actor *o) { VE *e = VENT(o, 0x140); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline s32 iround(f32 x) { return (s32)(x + 0.5f); }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern char *D_003F8BC4, *D_003F8BCC, *D_003F8BD4;
extern Self *D_003F8BD8;
extern char D_003F8970[];

/* chamadas virtuais com argumentos: o this e a entrada saem antes dos argumentos */
#define PUSH(m, who, v) ({ Actor *m_ = (m); VE *e_ = VENT(m_, 0x30); char *t_ = (char *)m_ + e_->d; \
    ((void (*)(void *, Actor *, V3 *))e_->f)(t_, who, v); })
#define SETF(m, x) ({ Actor *m_ = (m); VE *e_ = VENT(m_, 0x60); char *t_ = (char *)m_ + e_->d; \
    ((void (*)(void *, s32))e_->f)(t_, x); })

void FUN_002141d8(Self *self)
{
    union { V3 v; V2 d; } u;
    V3 d;

    if (self->t == iround(self->tMax * 0.75f) && self->target.p) {
        Actor *o = self->o;

        void *anim = lump_get_entry(*o->names, o->f3DC ? D_003F8BCC : D_003F8BC4, 1);

        FUN_00106a88(0.2f, self->o->pool, anim, 3);
    }
    if (self->t >= self->tMax) {
        Handle *h = &self->target;
        Rope *c;

        if (self->target.p) {
            Rope *a = &self->a;

            FUN_00196f30(a, 20);
            FUN_001977c8(a, 0.05f);
            D_003F8BD8 = self;
            {
                Actor *m = o_140(handle_target(h));
                VE *e = VENT(m, 0x30);

                ((void (*)(void *, void (*)(void)))e->f)((char *)m + e->d, FUN_00213eb0);
            }
            {
                Actor *m = m_38(o_120(handle_target(h)));
                VE *e = VENT(m, 0x30);
                char *t = (char *)m + e->d;

                ((void (*)(void *, Actor *, s32))e->f)(t, handle_target(h), 0x20);
            }
            {
                Actor *o = handle_target(h);

                FUN_00188fd0(o, actor_get_flags(handle_target(h)) | ((s64)0x8000 << 22));
            }
            SETF(o_118(handle_target(h)), (u8)(m_58(o_118(handle_target(h))) | 4));
            {
                V3 *p = o_pos(self->o);

                v3_set(&u.v, 0.0f, 0.0f, (p->z - o_pos(handle_target(h))->z) * 60.0f);
            }
            FUN_00186828(handle_target(h), &u.v, 0, 0, 0, 0);
            {
                V3 *p = o_pos(handle_target(h));

                v3_sub3(&d, p, o_pos(self->o));
            }
            self->dist = sqrtf(d.x * d.x + d.y * d.y);
            self->speed = (s32)(stat(self, D_003F8970) * 800.0f);
            self->phase = 0;
            self->yaw = o_yaw(self->o);
            self->sound = FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8BD4, 1), self->o, 1.0f);
            FUN_001a36b8(self->sound);
        } else {
            FUN_00197400(&self->a);
        }
        c = &self->c;
        {
            f32 k = o_rad(handle_target(h));

            u.d.x = 1.0f;
            u.d.y = 0.0f;
            FUN_00197608(c, 4, &u.d, k * 0.5f);
        }
        self->t = 0;
        self->tMax = 16;
        self->state = 2;
    }
}
