/* FUN_002b7d38: liga ou desliga o objeto apontado pelo handle de self, conforme o dono atual.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Node { char p0[0xC]; void *obj; } Node;
typedef struct Handle { Node *n; } Handle;
typedef struct Self { VE *vt; Handle h; } Self;

typedef s32 (*BoolFn)(void *);
typedef Obj *(*ObjFn)(void *);
typedef Handle *(*HandleFn)(void *);
typedef void (*DropFn)(void *, void *, s32);

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);

#define CALL(t, o, n) ((t)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d)

static inline Obj *slot36(Obj *o) { return CALL(ObjFn, o, 36); }
static inline Obj *slot37(Obj *o) { return CALL(ObjFn, o, 37); }
static inline Obj *slot7(Obj *o) { return CALL(ObjFn, o, 7); }
static inline Handle *slot3(Obj *o) { return CALL(HandleFn, o, 3); }

static inline void call2(Obj *o, void *a, s32 b)
{
    ((DropFn)o->vt[2].f)((char *)o + o->vt[2].d, a, b);
}

static inline void call7(Obj *o, void *a, s32 b)
{
    ((DropFn)o->vt[7].f)((char *)o + o->vt[7].d, a, b);
}

static inline s32 handle_valid(Handle *h)
{
    s32 r = 0;

    if (h->n)
        r = h->n->obj != 0;
    return r;
}

static inline s32 handle_eq(Handle *h, void *p)
{
    s32 r = 0;
    if ((!h->n && !p) || (h->n && h->n->obj == p)) r = 1;
    return r;
}

static inline s32 handle_ne(Handle *h, void *p)
{
    s32 r = 0;
    if ((!h->n && p) || (h->n && h->n->obj != p)) r = 1;
    return r;
}

static inline s32 handle_empty(Handle *h)
{
    s32 r = 0;

    if (!h->n || !h->n->obj)
        r = 1;
    return r;
}

static inline void detach(Handle *h)
{
    Obj *old = handle_target(h);

    handle_set(h, 0);
    call2(slot37(old), old, 0);
}

void StandardSlave_v5(Self *self, Obj *owner, Obj *obj)
{
    if (obj) {
        if (!CALL(BoolFn, self, 10)) {
            if (handle_eq(slot3(slot37(obj)), owner)) {
                if (handle_ne(&self->h, obj)) {
                    if (handle_valid(&self->h))
                        detach(&self->h);
                    handle_set(&self->h, obj);
                }
            }
        }
    } else if (handle_valid(&self->h)) {
        if (handle_eq(slot3(slot37(handle_target(&self->h))), owner)) {
            detach(&self->h);
        } else {
            if (handle_empty(slot3(slot37(handle_target(&self->h)))))
                handle_set(&self->h, 0);
        }
        call7(slot7(slot36(owner)), owner, 0x10);
    }
}
