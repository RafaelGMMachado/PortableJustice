/* FUN_002a93f8: construtor de um objeto lancado pelo dono; os tipos 0x44 e 0x45 criam
 * auxiliares ou mudam a aparencia. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Handle { void *p; } Handle;
typedef struct Link {
    s32 a, b, c, d; /* 0x00 */
    void *vt;       /* 0x10 */
} Link;

typedef struct Self {
    void *vt;       /* 0x00 */
    s16 team;       /* 0x04 */
    char pad6[6];
    f32 height;     /* 0x0C */
    u8 alpha;       /* 0x10 */
    char pad11[0x27];
    V3 pos;         /* 0x38 */
    char pad44[0xD4];
    Link link;      /* 0x118 */
    V3 start;       /* 0x12C */
    V3 foot;        /* 0x138 */
    s32 f144;
    s32 f148;
    s8 kind;        /* 0x14C */
    char pad14D[3];
    s32 f150;
    s32 sound;      /* 0x154 */
    Handle fx0;     /* 0x158 */
    Handle fx1;     /* 0x15C */
    Handle fx2;     /* 0x160 */
    u16 t0;         /* 0x164 */
    u16 t1;         /* 0x166 */
    u16 t2;         /* 0x168 */
    u16 t3;         /* 0x16A */
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
} Self;

extern char D_003C2B08[];
extern char D_003C17A8[];
extern char D_003C1780[];
extern char D_003E57E0[];
extern char D_003E57F8[];
extern char D_003E5810[];
extern char D_003E5820[];

extern void Breakable_construct(Self *, void *, V3 *, void *);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern u64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
extern void *FUN_001846f0(void *name, V3 *pos, s16 team, void *owner);
extern s32 FUN_00185330(void *, void *, s32);
extern s32 FUN_00185588(void *, void *, s32);
extern void FUN_00181ce8(Self *);
extern void FUN_00121e00(Self *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void link_init(Self *self, Link *l) {
    l->vt = D_003C2B08;
    self->link.a = 0;
    self->link.b = 0;
    l->c = 0;
    l->d = -1;
}

static inline void handle_init(Handle *h) {
    h->p = 0;
    handle_set(h, 0);
}

Self *ScientificTank_construct(Self *self, void *arg, V3 *at, void *owner, s8 kind) {
    V3 from;
    V3 tmp;
    V3 off;

    from = *at;
    Breakable_construct(self, arg, &from, owner);
    link_init(self, &self->link);
    self->link.vt = D_003C1780;
    self->vt = D_003C17A8;
    v3_set(&self->start, 0.0f, 0.0f, 0.0f);
    v3_set(&self->foot, 0.0f, 0.0f, 0.0f);
    self->kind = kind;
    self->f144 = 0;
    self->sound = 0;
    handle_init(&self->fx0);
    handle_init(&self->fx1);
    handle_init(&self->fx2);
    self->f17C = -1;
    self->f16C = 0;
    self->f178 = 0;
    self->f180 = 0;
    self->start = self->pos;
    v3_set(&off, 0.0f, 0.0f, self->height - 12.0f);
    v3_add(&tmp, &self->pos, &off);
    self->foot = tmp;
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000);
    self->f148 = 0;
    self->f150 = 0;
    if (self->kind == 0x44) {
        FUN_00188fd0(self, actor_get_flags(self) | 0x1000000000ULL);
        tmp = self->start;
        handle_set(&self->fx0, FUN_001846f0(D_003E57E0, &tmp, self->team, owner));
        tmp = self->start;
        handle_set(&self->fx1, FUN_001846f0(D_003E57F8, &tmp, self->team, owner));
        {
            void *o = handle_target(&self->fx0);

            FUN_00188fd0(o, actor_get_flags(handle_target(&self->fx0)) | 0x4000000);
        }
        {
            void *o = handle_target(&self->fx1);

            FUN_00188fd0(o, actor_get_flags(handle_target(&self->fx1)) | 0x4000000);
        }
        self->t3 = 0;
        self->t2 = 0;
        self->t1 = 0;
        self->t0 = 0;
        {
            s32 r = FUN_00185330(owner, D_003E5810, 0);

            if (r == 1) {
                self->f178 = r;
            }
        }
    } else if (self->kind == 0x45) {
        self->f174 = 0;
        self->f170 = 0;
        FUN_00188fd0(self, actor_get_flags(self) | 0x1000000000ULL);
        self->alpha = 0xFF;
    }
    self->sound = FUN_00185588(owner, D_003E5820, 0);
    FUN_00181ce8(self);
    FUN_00121e00(self);
    return self;
}
