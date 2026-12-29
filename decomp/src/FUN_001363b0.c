/* FUN_001363b0: EffectE7L1RecycleOneshot, atualizacao: no primeiro quadro revive o ator, manda-o
 * tocar a animacao de reciclagem e o leva ao ponto de volta; no segundo libera a flag e acaba.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

/* EffectE7L1RecycleOneshot */
typedef struct Self {
    s32 f00;
    s32 actor;           /* 0x04 */
    VEnt *vt;            /* 0x08 */
    s32 spot;            /* 0x0C */
    s32 tick;            /* 0x10 */
} Self;

struct Base {
    s32 a;
    s32 b;
    void *vt;
};
struct Derived {
    s32 a;
    s32 b;
    void *vt;
    s16 x12;
    s16 x14;
    u8 x16;
};

extern char D_003B57F0[];
extern char D_003CAFE0[];

extern void *handle_target(s32 *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00181ce8(void *);
extern void FUN_00258558(void *);
extern void FUN_00258288(void *);
extern void *FUN_00380ef8(void *);
extern void ScriptFunction_construct_0019d028(struct Derived *, struct Base *);
extern void ScriptFunction_destroy(void *, s32);

static inline Obj *vobj(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

/* delete self: destrutor virtual (vptr em +8) com 3 */
static inline void self_delete(Self *self)
{
    if (self) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
}

s32 EffectE7L1RecycleOneshot_v2(Self *self)
{
    struct Derived x;
    struct Base tmp;
    Obj *a;

    self->tick++;
    a = handle_target(&self->actor);
    if (!(actor_get_flags(a) & 0x10))
        FUN_00181ce8(a);
    if (!(actor_get_flags(handle_target(&self->spot)) & 0x10))
        FUN_00181ce8(handle_target(&self->spot));
    if (self->tick == 1) {
        s32 k = 19;

        FUN_00258558(a);
        FUN_00258288(a);
        {
            Obj *o = vobj(vobj(a, 36), 7);
            struct Base *tp = &tmp;
            VEnt *e = &o->vt[9];
            void *t = (char *)o + e->delta;
            Obj *s = FUN_00380ef8(vobj(vobj(a, 40), 2));
            VEnt *se = &s->vt[1];

            ((void (*)(struct Base *, void *, char *))se->fn)(tp, (char *)s + se->delta, D_003CAFE0);
            ScriptFunction_construct_0019d028(&x, tp);
            x.vt = D_003B57F0;
            x.x12 = 0;
            x.x14 = 0;
            x.x16 = k;
            ((void (*)(void *, struct Derived *))e->fn)(t, &x);
            x.vt = D_003B57F0;
            ScriptFunction_destroy(&x, 2);
            ScriptFunction_destroy(tp, 2);
        }
        {
            VEnt *e = &a->vt[2];
            void *t = (char *)a + e->delta;

            ((void (*)(void *, void *))e->fn)(t, vobj(handle_target(&self->spot), 1));
        }
        FUN_00188fd0(a, actor_get_flags(a) | 0x200000);
        FUN_00181ce8(a);
    } else if (self->tick >= 2) {
        FUN_00188fd0(a, actor_get_flags(a) & ~0x200000);
        self_delete(self);
    }
    return 1;
}
