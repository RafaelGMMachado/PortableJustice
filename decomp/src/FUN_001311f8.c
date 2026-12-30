/* FUN_001311f8: efeito preso a um ator: pisca enquanto conta, depois avisa os alvos proximos.
 * Devolve 0 quando o efeito se apaga. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Vt {
    struct VE *vt;
} Vt;

typedef struct Comp {
    char p0[0x30];
    struct VE *vt;          /* 0x30 */
} Comp;

typedef struct Actor {
    struct VE *vt;          /* 0x000 */
    char p4[0x780];
    s32 state;              /* 0x784 */
    char p788[0xA8];
    Comp *comp;             /* 0x830 */
} Actor;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    s32 a;                  /* 0x00 */
    Handle h;               /* 0x04 */
    struct VE *vt;          /* 0x08 */
    union {
        u32 raw;            /* 0x0C */
        struct {
            u32 armed : 1;
            u32 count : 3;
        } b;
    } f;
} Obj;

typedef struct List {
    void *head;
} __attribute__((aligned(16))) List;

typedef Vt *(*ObjFn)(void *);
typedef void (*ColorFn)(void *, u32);
typedef u32 (*GetColorFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef s16 (*AngFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef void (*DelFn)(void *, s32);
typedef void (*VoidFn)(void *);

extern Actor *handle_target(Handle *h);
#ifdef __mips__
extern void FUN_00322348(V3 *pos, f32 r, s16 ang, f32 fov, f32 dist, s64 mask, List *list, void *p, s32 a, s32 b, s32 c);
#else
extern void FUN_00322348(V3 *pos, f32 r, s16 ang, f32 fov, f32 dist, TargetMask mask, List *list, void *p, s32 a, s32 b, s32 c);
#endif
extern void list_free_all(List *l);

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline s32 ne(s32 a, s32 b) {
    return a != b;
}

static inline void set_color(Actor *a, u32 color) {
    struct VE *e = VENT(a, 39);
    Vt *m = ((ObjFn)e->f)(THIS(a, e));
    struct VE *g = VENT(m, 11);

    ((ColorFn)g->f)(THIS(m, g), color);
}

static inline u32 color_of(Actor *a) {
    struct VE *e = VENT(a, 39);
    Vt *m = ((ObjFn)e->f)(THIS(a, e));
    struct VE *g = VENT(m, 10);

    return ((GetColorFn)g->f)(THIS(m, g));
}

static inline void destroy(Obj *o) {
    if (o != 0) {
        struct VE *e = VENT(o, 21);
        ((DelFn)e->f)(THIS(o, e), 3);
    }
}

s32 EffectManhunterBlock_v2(Obj *self) {
    Actor *a = handle_target(&self->h);

    if (!(self->f.raw & 1) || ne(a->state, 0xF)) {
        set_color(a, 0);
        destroy(self);
        return 0;
    }
    if (self->f.raw & 0xE) {
        set_color(a, 0xFF000000);
        self->f.b.count--;
    } else if ((color_of(handle_target(&self->h)) >> 24) <= 0x64) {
        List hit;
        V3 pos;
        struct VE *e;
        struct VE *g;
        s16 ang;

        hit.head = 0;
        e = VENT(a, 1);
        pos = *((PosFn)e->f)(THIS(a, e));
        e = VENT(a, 3);
        ang = ((AngFn)e->f)(THIS(a, e));
        g = VENT(a, 5);
        FUN_00322348(&pos, ((FloatFn)g->f)(THIS(a, g)) * 10.0f, ang, -1.0f, 0.0f, (s64)0x8000 << 21,
                     &hit, 0, 0, 0, 0);
        if (hit.head != 0)
            set_color(a, 0x64000000);
        list_free_all(&hit);
    }
    {
        Comp *c = a->comp;
        struct VE *e = VENT(c, 2);
        ((VoidFn)e->f)(THIS(c, e));
    }
    return 1;
}
