/* FUN_002b83f8: troca o objeto preso ao componente, avisando o antigo e o novo (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; char p4[0x28]; const char *name; } Obj;
typedef struct Node { s32 pad[3]; Obj *obj; } Node;
typedef struct Handle { Node *p; } Handle;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

typedef struct Self {
    s32 p0;
    Handle h;                   /* 0x04 */
    s32 f8;
    s32 fC;
} Self;

extern Obj *D_003F7540;
extern char D_003E5F50[];
extern char D_003F9A10[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern Obj *handle_target(Handle *h);
extern void handle_set(Handle *h, Obj *o);

typedef s32 (*StrFn)(void *, Str *, Str *, Str *);
typedef void *(*GetFn)(void *);
typedef void (*SetFn)(void *, Obj *, Obj *);

static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((GetFn)e->fn)((char *)o + e->delta);
}

static inline void notify(Obj *o, Obj *who)
{
    void *c = vcall(o, 38);
    VEnt *e = &((Obj *)c)->vt[5];

    ((SetFn)e->fn)((char *)c + e->delta, o, who);
}

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline s32 query(const char *name)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str d, f, g;

    string_key_make(&d, D_003E5F50);
    string_key_make(&f, name);
    string_key_make(&g, D_003F9A10);
    return ((StrFn)e->fn)(p, &d, &f, &g);
}

static inline s32 busy(Handle *h)
{
    return h->p != 0 && h->p->obj != 0;
}

static inline s32 holds(Handle *h, Obj *o)
{
    s32 r = 0;

    if ((h->p == 0 && o == 0) || (h->p != 0 && h->p->obj == o))
        r = 1;
    return r;
}

static inline s32 invalid(Handle *h)
{
    return !h->p || !h->p->obj;
}

static inline void release(Handle *h)
{
    Obj *o = handle_target(h);

    handle_set(h, 0);
    notify(o, 0);
}

void StandardMaster_v2(Self *self, Obj *who, Obj *obj)
{
    if (obj != 0) {
        if (vcall(vcall(obj, 38), 10) != 0)
            return;
        self->f8 = 0;
        if (busy(&self->h))
            release(&self->h);
        {
            s32 found;

            {
                Str a, b, c;
                Obj *o = datamgr();
                VEnt *e = &o->vt[16];
                char *p = (char *)o + e->delta;

                string_key_make(&a, D_003E5F50);
                string_key_make(&b, obj->name);
                string_key_make(&c, D_003F9A10);
                found = ((StrFn)e->fn)(p, &a, &b, &c);
            }
            if (found) {
                s32 r = query(obj->name);

                if (r == 1)
                    self->fC = r;
                else
                    self->fC = 0;
            } else {
                self->fC = 0;
            }
        }
        handle_set(&self->h, obj);
        notify(obj, who);
    } else if (busy(&self->h)) {
        if (holds((Handle *)vcall(vcall(handle_target(&self->h), 38), 6), who)) {
            release(&self->h);
        } else {
            if (invalid((Handle *)vcall(vcall(handle_target(&self->h), 38), 6)))
                handle_set(&self->h, 0);
        }
    }
}
