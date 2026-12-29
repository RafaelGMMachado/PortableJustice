#include "../include/function_names.h"
#include "../include/common.h"

/* Construtor do componente de 0x6C bytes (base FUN_0011b358): guarda duas cópias da cor do dono (hipótese). */
typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct VObj {
    VEntry *vt;
} VObj;

typedef struct Handle {
    s32 h;
} Handle;

typedef struct {
    s32 r, g, b, a;
} Cor;

typedef struct Obj {
    s32 f0;
    Handle h4;          /* 0x04 */
    char *vt;           /* 0x08 */
    char padC[0x20];
    s32 f2C;            /* 0x2C */
    s32 f30;
    s32 f34;
    Cor c1;             /* 0x38 */
    Cor c2;             /* 0x48 */
    s16 f58;
    u8 f5A;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
} Obj;

extern char D_003B5388[];
extern void Effect_construct(Obj *, VObj *);
extern VObj *handle_target(Handle *);

typedef VObj *(*GetObjFn)(void *);
typedef u32 (*GetU32Fn)(void *);
typedef s32 (*GetS32Fn)(void *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))
static inline VObj *vobj(VObj *o, s32 off)
{
    VEntry *e = VENT(o, off);

    return ((GetObjFn)e->f)((char *)o + e->d);
}

static inline u32 vu32(VObj *o, s32 off)
{
    VEntry *e = VENT(o, off);

    return ((GetU32Fn)e->f)((char *)o + e->d);
}

static inline s32 vs32(VObj *o, s32 off)
{
    VEntry *e = VENT(o, off);

    return ((GetS32Fn)e->f)((char *)o + e->d);
}

static inline void set_cor(Obj *o, u32 v)
{
    {
    s32 r = v & 0xFF;
    s32 g = (v >> 8) & 0xFF;
    s32 b = (v >> 16) & 0xFF;
    s32 a = v >> 24;
    o->c2.a = a;
    o->c1.a = a;
    o->c2.g = g;
    o->c1.g = g;
    o->c2.r = r;
    o->c1.r = r;
    o->c2.b = b;
    o->c1.b = b;
    }
}

Obj *EffectFrozen_construct(Obj *self, VObj *actor, f32 f, s32 a, s32 b)
{
    Handle *h = &self->h4;

    Effect_construct(self, actor);
    self->f2C = a;
    self->f34 = a;
    self->f30 = 0;
    self->vt = D_003B5388;
    self->f5A = (self->f5A | 1) & ~6;
    set_cor(self, vu32(vobj(handle_target(h), 0x138), 0x50));
    self->f58 = vs32(actor, 0x18);
    if (vs32(vobj(handle_target(h), 0x130), 0x20) & 1)
        self->f5C = 1;
    else
        self->f5C = 0;
    self->f60 = b / 8;
    self->f64 = 1;
    self->f68 = 0;
    return self;
}
