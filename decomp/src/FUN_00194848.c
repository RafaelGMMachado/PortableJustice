/* FUN_00194848: tenta colocar um objeto na grade, ocupando um de 15 slots (hipotese). */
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
extern void FUN_00194358(Obj *, V3 *, f32);
extern void FUN_00195fe8(Obj *);
#ifdef __mips__
extern V3 FUN_00193de8(Obj *, V3 *, u16, f32);
extern s32 FUN_001938f0(Slot *, V3 *, u16, u8, f32);
#else  /* no PC, a ordem dos parâmetros e a struct devolvida (16 bytes) são as da definição */
typedef struct { V3 pos; s32 cell; } Spot;
extern Spot FUN_00193de8(f32, Obj *, V3 *, u16);
extern s32 FUN_001938f0(Slot *, V3 *, f32, u16, u8);
#define FUN_00193de8(o, p, kind, r) (FUN_00193de8(r, o, p, kind).pos)
#define FUN_001938f0(slot, p, kind, flag, r) FUN_001938f0(slot, p, r, kind, flag)
#endif
extern void handle_set(Handle *, Obj *);
extern void FUN_001961d8(void *, Obj *, V3 *, u16, u8);

static inline V3 *position(Obj *o)
{
    struct VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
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

s32 FUN_00194848(Self *self, Obj *obj, V3 *pos, u16 kind, u8 flag)
{
    V3 p;
    s32 a, b;
    s32 cell;
    s32 i;

    p.x = pos->x;
    p.y = pos->y;
    a = 0;
    b = 0;
    cell = FUN_001924c8(&p, &a, &b);
    {
        V3 *v = position(obj);
        set2(&p, v->x, v->y);
    }
    if (cell == FUN_001924c8(&p, &a, &b)) {
        enable(body_of(owner_of(obj)), 0, 0);
        return 0;
    }
    FUN_00196008(obj);
    if (FUN_001926a8(position(obj), 0, -1)) {
        FUN_00194358(obj, pos, 24.0f);
        FUN_00195fe8(obj);
        return 1;
    }
    p = *pos;
    if (FUN_001926a8(pos, kind, -1)) {
        V3 t = FUN_00193de8(obj, pos, kind, 12.0f);
        p = t;
    }
    if (self->count < 15) {
        for (i = 0; i < 15; i++) {
            if (holds(&self->slots[i].h, obj)) {
                FUN_001938f0(&self->slots[i], &p, kind, flag, 0.0f);
                return 1;
            }
            if (invalid(&self->slots[i].h)) {
                assign(&self->slots[i], obj);
                if (FUN_001938f0(&self->slots[i], &p, kind, flag, 0.0f)) {
                    self->count++;
                    return 1;
                }
                assign(&self->slots[i], 0);
                break;
            }
        }
    }
    FUN_001961d8(self->other, obj, &p, kind, flag);
    FUN_00195fe8(obj);
    return 0;
}
