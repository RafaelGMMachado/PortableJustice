/* FUN_0021c5b8: construtor de um poder que agarra o alvo e o faz brilhar (Power::GlowOscillator em
 * +0x34). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Handle { void *p; } Handle;

typedef struct Glow {
    Handle h;            /* 0x00 */
    char p04[0x2C];
    char *vt;            /* 0x30 */
} Glow;

typedef struct Hit {
    char p00[0xC];
    void *body;          /* 0x0C */
} Hit;

typedef struct Owner {
    VEnt *vt;            /* 0x000 */
    char p004[0xA8 - 4];
    char pool[0x1B4 - 0xA8]; /* 0x0A8 */
    Hit *hit;            /* 0x1B4 */
    char p1B8[0x260 - 0x1B8];
    char **model;        /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;            /* 0x3DC */
    char p3E0[0x830 - 0x3E0];
    Glow *glow;          /* 0x830 */
} Owner;

typedef struct Info {
    char p00[0x48];
    u8 kind;             /* 0x48 */
} Info;

typedef struct Def {
    char p000[0x308];
    Info info;           /* 0x308 */
} Def;

typedef struct Self {
    s32 f00;
    u32 seed;
    s32 level;           /* 0x08 */
    Def *def;            /* 0x0C */
    Owner *owner;        /* 0x10 */
    s32 f14;
    s32 state;           /* 0x18 */
    s32 f1C;
    s32 end;             /* 0x20 */
    s32 f24;
    s32 f28;
    char *vt;            /* 0x2C */
    Handle target;       /* 0x30 */
    Glow glow;           /* 0x34 */
    void *anim;          /* 0x68 */
    s32 t6C;             /* 0x6C */
    s32 t70;             /* 0x70 */
} Self;

typedef struct CheatLevel { s32 n; } CheatLevel;

asm(".extern D_003F8C68, 4");
asm(".extern D_003F8C6C, 4");
extern char *D_003F8C68;
extern char *D_003F8C6C;
extern char D_003B9DE0[];
extern char D_003B8EC8[];
extern char D_003DCE90[];
extern char D_003F8970[];
extern s32 D_003F736C;
extern CheatLevel D_003F7F60;
extern char *D_003A9DE8[];

extern void Spell_construct(Self *, s32, Owner *, Def *, s32);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
#ifdef __mips__
extern void FUN_001c9ed0(void *, s32, s64, s32, f32, f32, f32);
#else
extern void FUN_001c9ed0(void *, s32, TargetMask, s32, f32, f32, f32);
#endif
extern Glow *FUN_001f6138(Glow *, Glow *);
extern void FUN_001f61d8(void *, s32, s32);
extern void FUN_001f62b0(void *, u32);
extern void FUN_00274768(Owner *);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void handle_init(Handle *h)
{
    h->p = 0;
    handle_set(h, 0);
}

static inline void glow_init(Glow *g)
{
    g->vt = D_003B8EC8;
    handle_init(&g->h);
}

static inline void *hit_body(Owner *o)
{
    void *b = o->hit;

    if (b)
        b = ((Hit *)b)->body;
    return b;
}

/* Nivel do poder: o global de teste vale so de 1 a 5. */
static inline s32 get_level(Self *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(Self *self, char *name)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, name, D_003A9DE8[(u8)get_level(self)]);
}

Self *SpellPhaseCharge_construct(Self *self, s32 a1, s32 a2, s32 a3, Owner *owner, Def *def)
{
    void *anim;
    void *body;

    Spell_construct(self, a3, owner, def, 1);
    self->vt = D_003B9DE0;
    handle_init(&self->target);
    glow_init(&self->glow);
    self->state = 3;
    anim = lump_get_entry(*self->owner->model, self->owner->f3DC ? D_003F8C6C : D_003F8C68, 1);
    FUN_00106a88(0.2f, self->owner->pool, anim, 0x806);
    self->end = D_003F736C + FUN_001085f8(anim);
    FUN_001c9ed0(self->owner, self->owner->f3DC, (s64)0x8000 << 21, 0, 0.0f, 70.0f, 90.0f);
    body = hit_body(self->owner);
    if (body) {
        handle_set(&self->target, body);
        FUN_001f6138(&self->glow, self->owner->glow);
        FUN_001f61d8(&self->glow, 0, 0);
        FUN_001f62b0(&self->glow, 0xDE7E0D0E);
        handle_set(&self->glow.h, handle_target(&self->target));
        FUN_00274768(self->owner);
    }
    self->anim = anim;
    self->t6C = FUN_00108660(anim, 3, 0.41666666f);
    self->t70 = FUN_00108660(self->anim, 3, 1.0f);
    {
        void *snd = lump_get_entry(*self->owner->model, D_003DCE90, 1);
        V3 pos = *(V3 *)vobj(self->owner, 1);

        FUN_001a4640(snd, &pos, 1.0f);
    }
    {
        Obj *fx = vobj(self->owner, 42);
        VEnt *e = &fx->vt[14];
        void *t = (char *)fx + e->delta;

        ((void (*)(void *, f32))e->fn)(t, stat(self, D_003F8970));
    }
    return self;
}
