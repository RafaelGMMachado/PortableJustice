/* Construtor derivado de FUN_0027e0d8: efeito com 20 particulas e som no ator. */
#include "../include/function_names.h"
asm(".extern D_003F9830, 4");
#include "../include/common.h"

typedef struct VT0 {
    s16 off;
    s16 pad;
    void *ti;
} VT0;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Sub {
    s32 f0;
    s32 f4;
} Sub;

typedef struct Elem {
    f32 f0;
    f32 f4;
    s16 f8;
    s16 pad;
} Elem;

typedef struct Handle {
    void *p;
    s32 pad[3];
} Handle;

typedef struct Cfg {
    char pad0[0xC];
    f32 fC;
} Cfg;

typedef struct Obj {
    s32 f0;
    Cfg *f4;
    u32 flags;
    s32 fC;
    const void *vt;
    s32 f14;
    s32 f18;
    Sub sub;
    char b24[0x30];
    Elem e[20];
    s32 sound;
    s32 f148;
} Obj;

extern char D_003BEE28[];
extern char D_003E4778[];
extern char *D_003F9830;
extern struct { u32 seed; } D_003F7278;

extern void ProjectileEffect_construct(Obj *, char *, s32);
extern void *memset(void *, s32, u32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub *, V3 *, V3 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern char *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void *handle_target(void *);
extern void handle_set(Handle *, void *);
extern void list_free_all(Handle *);
extern void FUN_001a36b8(s32);
extern void ActorProjectile_type(void);
extern void GameObject_type(void);

static inline void sub_init(Sub *s)
{
    s->f0 = 0;
    s->f4 = 0;
}

static inline char *dcast(char *p)
{
    VT0 *vt;
    char *r = 0;

    if (p) {
        vt = *(VT0 **)p;
        r = lib_dynamic_cast(vt->ti, (void *)ActorProjectile_type, 1, p + vt->off, (void *)GameObject_type, p);
    }
    return r;
}

static inline void h_zero(Handle *h) { h->p = 0; }
static inline void h_ctor(Handle *h, void *p) { h->p = 0; handle_set(h, p); }
static inline void h_copy(Handle *h, Handle *o) { h->p = 0; handle_set(h, handle_target(o)); }
static inline void h_set(Handle *h, Handle *o) { handle_set(h, handle_target(o)); }

Obj *WhirlpoolEffect_construct(Obj *self, char *actor, s32 a2)
{
    V3 a;
    V3 b;
    V3 *mv;
    Elem *p;
    s32 i;
    s32 j;
    f32 r;
    f32 h;
    void *snd;

    ProjectileEffect_construct(self, actor, a2);
    self->vt = D_003BEE28;
    sub_init(&self->sub);
    lib_memset(self->b24, 0, 0x30);
    mv = &b;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    b.x = 0.0f;
    mv->y = 1.0f;
    b.z = 0.0f;
    FUN_00383760(&self->sub, &a, mv);
    for (j = 19, p = self->e; j != -1; j--, p++) {
        p->f0 = 1.0f;
        p->f4 = 0.0f;
        p->f8 = 0;
    }
    self->sound = -1;
    self->flags |= 0x14;
    self->f148 = 0;
    self->f4->fC = 50.0f;
    h = 0.0f;
    r = 5.0f;
    for (i = 0; i < 20; i++) {
        u32 s;

        self->e[i].f0 = r;
        self->e[i].f4 = h;
        r += 1.5f;
        h += 3.0f;
        s = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
        D_003F7278.seed = s;
        self->e[i].f8 = (s16)(s >> 16);
    }
    FUN_00188fd0(actor, actor_get_flags(actor) | ((s64)0x8000 << 20));
    snd = lump_get_entry(D_003E4778, D_003F9830, 1);
    {
        char *t = dcast(actor);
        Handle hd;
        Handle *h;

        h_copy(&hd, (Handle *)(t + 0x5C));
        self->sound = FUN_001a43f8(snd, handle_target(&hd), 1.0f);
        list_free_all(&hd);
    }
    FUN_001a36b8(self->sound);
    return self;
}
