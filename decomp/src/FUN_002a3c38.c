/* FUN_002a3c38: construtor de projetil (base FUN_0026bb60) com dois clipes, animacao em +0x13C e
 * altura ajustada ao chao. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Sub {
    struct VE *vt;
} Sub;

typedef struct Slot {
    s32 x0, x4;
    char p8[0x14];
    s16 h1C;
    char p1E[2];
} Slot;                     /* 0x20 */

typedef struct Pool {
    s32 x0;
    s8 n, max;
    s16 flags;
    Slot e[1];
} Pool;                     /* 0x28 */

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    void *vtbl;             /* 0x000 */
    char p4[0x34];
    V3 pos;                 /* 0x038 */
    char p44[0x1C];
    Sub mover;              /* 0x060 */
    char p64[0x78];
    Sub dc;                 /* 0x0DC */
    char pE0[0x38];
    Handle h118;            /* 0x118 */
    char name[0x20];        /* 0x11C */
    Pool pool;              /* 0x13C */
    f32 f164;
    s32 x168;
    s32 x16C;
    s32 x170, x174;
    s32 x178;
    s16 h17C;
} Obj;

typedef void (*PlayFn)(void *, s32);
typedef void *(*SrcFn)(void *);
typedef void (*SetFn)(void *, f32);
typedef f32 (*GetFn)(void *);

extern void Breakable_construct(Obj *self, char *cls, BYREF(V3) pos, s32 a3);
extern void handle_set(Handle *h, void *p);
extern s32 lump_get_entry(char *name, char *clip, s32 a2);
extern void FUN_00187bd8(Obj *self, void *src);
extern void lib_strcpy(char *dst, char *src);
extern void FUN_00106570(Pool *p);
extern void FUN_002a40e0(Obj *self, char *clip, s32 kind);
extern void FUN_00181ce8(Obj *self);
extern f32 FUN_001b5610(s32 world, V3 *pos, f32 radius);
extern char D_003F9928[];
extern char D_003C2538[];
extern s32 D_003F7368;

static inline void handle_init(Handle *h, void *p) {
    h->p = 0;
    handle_set(h, p);
}

static inline void slot_init(Slot *s) {
    s->x0 = 0;
    s->x4 = 0;
    s->h1C = 0;
}

static inline void pool_init(Pool *p) {
    Slot *s;
    s32 i;

    p->x0 = 0;
    s = p->e;
    for (i = 0; i != -1; i--) {
        slot_init(s);
        s++;
    }
    p->max = 1;
}

static inline f32 ground(V3 pos) {
    return FUN_001b5610(D_003F7368, &pos, 10.0f);
}

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

Obj *SimpleAnimatedObject_construct_002a3c38(Obj *self, char *name, char *clip1, char *clip2, char *clip3, BYREF_PARAM(V3, pos)) { BYREF_LOCAL(V3, pos)
    Sub *m;

    Breakable_construct(self, D_003F9928, BYREF_ARG(pos), 0);
    self->vtbl = D_003C2538;
    handle_init(&self->h118, 0);
    pool_init(&self->pool);
    self->f164 = 1.0f;
    self->x168 = 1;
    self->x170 = 0;
    self->x174 = 0;
    self->x178 = 1;
    self->h17C = 0;
    m = &self->mover;
    {
        struct VE *e = VENT(m, 3);
        char *t = THIS(m, e);
        ((PlayFn)e->f)(t, lump_get_entry(name, clip1, 1));
    }
    {
        struct VE *e = VENT(m, 5);
        char *t = THIS(m, e);
        ((PlayFn)e->f)(t, lump_get_entry(name, clip2, 1));
    }
    {
        struct VE *e = VENT(m, 2);
        FUN_00187bd8(self, ((SrcFn)e->f)(THIS(m, e)));
    }
    lib_strcpy(self->name, name);
    FUN_00106570(&self->pool);
    FUN_002a40e0(self, clip3, 0x5805);
    FUN_00181ce8(self);
    {
        struct VE *e = VENT(m, 17);
        char *t = THIS(m, e);
        ((SetFn)e->f)(t, ground(self->pos));
    }
    {
        Sub *d = &self->dc;
        struct VE *s = VENT(d, 10);
        char *ts = THIS(d, s);
        struct VE *g = VENT(d, 9);
        ((SetFn)s->f)(ts, ((GetFn)g->f)(THIS(d, g)));
    }
    return self;
}
