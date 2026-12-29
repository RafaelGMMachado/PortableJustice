#include "../include/function_names.h"
asm(".extern D_003F8A3C, 4");
#include "../include/common.h"

/* Power::EffectGLDome::EffectGLDome. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Sub { s32 on; s32 id; char mat[0x30]; } Sub;
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub *, V3 *, V3 *);
static inline void sub_zero(Sub *s)
{
    s->on = 0;
    s->id = 0;
    lib_memset(s->mat, 0, 0x30);
}
/* macro: a e b sao temporarios do chamador e nao dividem a vaga com os locais seguintes */
#define SUB_INIT(s, a, b) \
    sub_zero(s); \
    v3_set(&a, 0.0f, 0.0f, 0.0f); \
    v3_set(&b, 0.0f, 1.0f, 0.0f); \
    FUN_00383760(s, &a, &b)
extern void handle_set(H *, void *);
static inline void h_init(H *h, void *p) { h->p = 0; handle_set(h, p); }

typedef struct Spot { s32 id; V3 pos; } Spot;
typedef struct Dome {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 fC;         /* 0x0C */
    Sub sub;        /* 0x10 */
    s32 nspot;      /* 0x48 */
    Spot spot[20];  /* 0x4C */
    f32 size;       /* 0x18C */
    f32 power;      /* 0x190 */
    s32 total;      /* 0x194 */
    s32 time;       /* 0x198 */
    s32 snd;        /* 0x19C */
    H shield;       /* 0x1A0 */
} Dome;
typedef struct Res { s32 name; } Res;
#define RES(o) ((*(Res **)((char *)(o) + 0x260))->name)

extern char D_003B88E8[];
extern s32 D_003F8A3C;
extern Dome *Effect_construct(Dome *, void *);
extern void *lump_get_entry(s32, s32, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern void *GLDome_construct(void *, f32, f32, V3 *, s32, void *);
#else
extern void *GLDome_construct(void *, V3 *, s32, void *, f32, f32);
#endif

static inline void spot_init(Spot *s) { s->id = -1; v3_set(&s->pos, 0.0f, 0.0f, 0.0f); }

Dome *Power_EffectGLDome_construct(Dome *self, void *owner, f32 size, f32 power, f32 secs)
{
    V3 a, b, pos;
    void *o;
    void *res;
    void *mem;
    Spot *p;
    s32 n;

    Effect_construct(self, owner);
    self->vt = D_003B88E8;
    SUB_INIT(&self->sub, a, b);
    self->nspot = 0;
    p = self->spot;
    n = 19;
    do {
        spot_init(p);
        n--;
        p++;
    } while (n != -1);
    self->size = size;
    self->power = power;
    self->total = (s32)(secs * 60.0f);
    self->time = 0;
    self->snd = -1;
    h_init(&self->shield, 0);
    self->fC = 1.0f;
    o = handle_target(&self->h);
    res = lump_get_entry(RES(o), D_003F8A3C, 1);
    self->snd = FUN_001a43f8(res, handle_target(&self->h), 1.0f);
    FUN_001a36b8(self->snd);
    mem = FUN_0017b380(0x80);
#ifdef __mips__
    handle_set(&self->shield, GLDome_construct(mem, self->size, power, ({ pos = *POS(owner); &pos; }), 0, o));
#else
    handle_set(&self->shield, GLDome_construct(mem, ({ pos = *POS(owner); &pos; }), 0, o, self->size, power));
#endif
    return self;
}
