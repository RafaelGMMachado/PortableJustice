/* FUN_003053a8: atualiza o objeto: desenha e avanca a maquina de estados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F736C, 4");
asm(".extern D_003FABF8, 4");

typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct State { s32 pad; VE *vt; } State;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Params {
    void *owner;
    f32 scale;
    V3 ofs;
    s16 f14;
    s32 f18;
} Params;

typedef struct Machine {
    s8 cur;
    s8 next;
    s8 prev;
    s8 pad;
    State **list;
} Machine;

typedef struct Self {
    VE *vt;             /* 0x000 */
    char p4[0x54];
    Machine m;          /* 0x058 */
    char p60[0x410];
    s32 ready;          /* 0x470 */
    char p474[0xC];
    s32 loaded;         /* 0x480 */
    s32 requested;      /* 0x484 */
} Self;

typedef Obj *(*ObjFn)(void *);
typedef void (*DrawFn)(void *, Params *);
typedef void (*ScaleFn)(void *, Params *, f32);
typedef void (*VoidFn)(void *);

extern s32 D_003F736C;
extern void *D_003FABF8;
extern s32 FUN_0010a648(void *);
extern void FUN_00305b98(Self *);

#define CALL(t, o, n) ((t)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d)

static inline Obj *slot36(Self *o) { return CALL(ObjFn, o, 36); }
static inline Obj *slot42(Self *o) { return CALL(ObjFn, o, 42); }
static inline Obj *slot8(Obj *o) { return CALL(ObjFn, o, 8); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void params_init(Params *p, void *owner, f32 scale)
{
    p->owner = owner;
    p->scale = scale;
    v3_set(&p->ofs, 0.0f, 0.0f, 0.0f);
    p->f14 = 0;
    p->f18 = 0;
}

static inline void machine_run(Self *self, Machine *m)
{
    if (m->next == self->m.cur)
        m->next = -1;
    if (m->next != -1) {
        CALL(VoidFn, m->list[self->m.cur], 2);
        m->prev = self->m.cur;
        self->m.cur = m->next;
        m->next = -1;
        CALL(VoidFn, m->list[self->m.cur], 1);
    }
    CALL(VoidFn, m->list[self->m.cur], 3);
}

void boss_Guardian_v23(Self *self)
{
    Machine *m = &self->m;
    Params p;

    params_init(&p, self, 1.0f);
    {
        Obj *o = slot42(self);

        ((DrawFn)o->vt[8].f)((char *)o + o->vt[8].d, &p);
    }
    {
        Obj *o = slot8(slot36(self));

        ((ScaleFn)o->vt[2].f)((char *)o + o->vt[2].d, &p, 1.0f);
    }
    if (m->next == 1 || self->m.cur == 1) {
        machine_run(self, m);
    } else {
        if (D_003F736C % 30 == 0)
            FUN_00305b98(self);
        if (!self->ready) {
            m->next = 0;
        } else if (!self->loaded) {
            if (!self->requested) {
                if (FUN_0010a648(D_003FABF8) == 4)
                    self->requested = 1;
            } else {
                if (FUN_0010a648(D_003FABF8) != 4)
                    self->loaded = 1;
            }
        } else {
            machine_run(self, m);
        }
    }
}
