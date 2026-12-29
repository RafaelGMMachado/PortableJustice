/* FUN_002a2ad0: construtor (base FUN_0026bb60) com um objeto filho no handle +0x118,
 * ajustado a 70% do tamanho do pai. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;
} Actor;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    VE *vt;                 /* 0x000 */
    s32 x4;
    f32 size;               /* 0x008 */
    char pC[0x2C];
    V3 pos;                 /* 0x038 */
    char p44[0xD4];
    Handle child;           /* 0x118 */
    s32 x11C;
    s32 x120;
} Obj;

typedef Actor *(*ObjFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef void (*ByteFn)(void *, u8);
typedef void (*SetFloatFn)(void *, f32);
typedef void (*SetPosFn)(void *, V3 *);

extern void *Breakable_construct(void *self, char *name, BYREF(V3) pos, s32 arg);
extern void handle_set(Handle *h, void *src);
extern Actor *handle_target(Handle *h);
extern void *FUN_0017b380(s32 size);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void GameObject_v6(void *o, f32 size);
extern void FUN_00181df0(void *o);
extern VE D_003C2820[];
extern char D_003E5620[];

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline void handle_init(Handle *h, void *src) {
    h->p = 0;
    handle_set(h, src);
}

static inline Actor *get_obj(Actor *a, s32 n) {
    VE *e = VENT(a, n);
    return ((ObjFn)e->f)(THIS(a, e));
}

Obj *SatteliteDish_construct(Obj *self, char *name, BYREF_PARAM(V3, pos), s32 arg) { BYREF_LOCAL(V3, pos)
    f32 scale = 0.7f;
    Actor *o;
    f32 height;
    V3 top;

    Breakable_construct(self, name, BYREF_ARG(pos), arg);
    self->vt = D_003C2820;
    handle_init(&self->child, 0);
    self->x11C = 0;
    self->x120 = 1;
    handle_set(&self->child, Breakable_construct(FUN_0017b380(0x118), D_003E5620, BYREF_ARG(pos), arg));
    o = handle_target(&self->child);
    FUN_00188fd0(o, actor_get_flags(handle_target(&self->child)) & ~0x2000);
    o = handle_target(&self->child);
    FUN_00188fd0(o, actor_get_flags(handle_target(&self->child)) | 0x04001800);
    {
        Actor *m = get_obj(handle_target(&self->child), 39);
        VE *e = VENT(m, 15);
        char *t = THIS(m, e);
        Actor *src = get_obj(handle_target(&self->child), 39);
        VE *g = VENT(src, 14);
        ((ByteFn)e->f)(t, ((IntFn)g->f)(THIS(src, g)) | 1);
    }
    {
        Actor *a = handle_target(&self->child);
        VE *e = VENT(a, 5);
        height = ((FloatFn)e->f)(THIS(a, e)) * scale;
    }
    {
        Actor *a = handle_target(&self->child);
        VE *e = VENT(a, 6);
        ((SetFloatFn)e->f)(THIS(a, e), height);
    }
    top = self->pos;
    top.z += 95.0f;
    {
        Actor *a = handle_target(&self->child);
        VE *e = VENT(a, 2);
        ((SetPosFn)e->f)(THIS(a, e), &top);
    }
    GameObject_v6(self, self->size * scale);
    FUN_00181df0(self);
    return self;
}
