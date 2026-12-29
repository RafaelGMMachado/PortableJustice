/* FUN_00194b60: tenta colocar um par de objetos na grade, ocupando um de 15 slots (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;

typedef struct { s32 pad[3]; Obj *obj; } Node;
typedef struct { Node *ref; } Handle;

typedef struct {
    s32 pad0;                   /* 0x00 */
    Handle h;                   /* 0x04 */
    char rest[0xDC - 8];
} Slot;

typedef struct {
    Slot *slots;                /* 0x00 */
    void *other;                /* 0x04 */
    s32 count;                  /* 0x08 */
} Self;

extern s32 FUN_001924c8(V3 *, s32 *, s32 *);
extern void FUN_00196008(Obj *);
extern s32 FUN_001926a8(V3 *, s32, s32);
extern void FUN_001947d8(Obj *, Obj *);
extern void FUN_00195fe8(Obj *);
extern V3 FUN_001942c0(Obj *, Obj *, u16);
#ifdef __mips__
extern s32 FUN_001938f0(Slot *, f32, V3 *, u16, u8);
#else  /* no PC a ordem dos parâmetros é a da definição */
extern s32 FUN_001938f0(Slot *, V3 *, f32, u16, u8);
#define FUN_001938f0(slot, r, p, kind, flag) FUN_001938f0(slot, p, r, kind, flag)
#endif
extern void handle_set(Handle *, Obj *);
extern void FUN_00196340(void *, Obj *, Obj *, u16, u8);

static inline V3 *position(Obj *o)
{
    struct VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 radius(Obj *o)
{
    struct VEnt *e = &o->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline Obj *owner_of(Obj *o)
{
    struct VEnt *e = &o->vt[36];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline Obj *body_of(Obj *o)
{
    struct VEnt *e = &o->vt[12];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void enable(Obj *o, s32 a, s32 b)
{
    struct VEnt *e = &o->vt[6];
    ((void (*)(void *, s32, s32))e->fn)((char *)o + e->delta, a, b);
}

static inline s32 holds(Handle *h, Obj *o)
{
    s32 r = 0;
    if ((h->ref == 0 && o == 0) || (h->ref != 0 && h->ref->obj == o))
        r = 1;
    return r;
}

static inline void set2(V3 *p, f32 x, f32 y) { p->x = x; p->y = y; }

static inline void assign(Slot *s, Obj *o) { handle_set(&s->h, o); }

static inline s32 invalid(Handle *h) { return !h->ref || !h->ref->obj; }

s32 FUN_00194b60(Self *self, Obj *obj, Obj *target, u16 kind, u8 flag)
{
    V3 p;
    struct {s32 v;} a, b;
    s32 cell;
    s32 i;
    f32 r;

    a.v = 0;
    b.v = 0;
    {
        V3 *v = position(target);
        set2(&p, v->x, v->y);
    }
    cell = FUN_001924c8(&p, &a.v, &b.v);
    {
        V3 *v = position(obj);
        set2(&p, v->x, v->y);
    }
    {
        s32 cell2 = FUN_001924c8(&p, &a.v, &b.v);
        r = radius(target);
        if (cell == cell2) {
            enable(body_of(owner_of(obj)), 0, 0);
            return 0;
        }
    }
    FUN_00196008(obj);
    if (FUN_001926a8(position(obj), kind, -1)) {
        FUN_001947d8(obj, target);
        FUN_00195fe8(obj);
        return 1;
    }
    FUN_00196008(target);
    p = *position(target);
    if (FUN_001926a8(position(target), kind, -1)) {
        V3 t = FUN_001942c0(obj, target, kind);
        p = t;
    }
    if (self->count < 15) {
        for (i = 0; i < 15; i++) {
            if (holds(&self->slots[i].h, obj)) {
                FUN_001938f0(&self->slots[i], r, &p, kind, flag);
                return 1;
            }
            if (invalid(&self->slots[i].h)) {
                assign(&self->slots[i], obj);
                if (FUN_001938f0(&self->slots[i], r, &p, kind, flag)) {
                    self->count++;
                    return 1;
                }
                assign(&self->slots[i], 0);
                break;
            }
        }
    }
    FUN_00196340(self->other, obj, target, kind, flag);
    FUN_00195fe8(obj);
    FUN_00195fe8(target);
    return 0;
}
