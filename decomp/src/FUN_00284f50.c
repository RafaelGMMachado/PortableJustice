/* Construtor derivado (base FUN_0027e0d8): pega dois recursos e, se houver ator, configura-o. */
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct {
    s16 d;
    s16 i;
    void (*f)();
} VE;

typedef struct {
    s16 off;
    s16 i;
    void *ti;
} VT0;

typedef struct Actor {
    VE *vtbl;
} Actor;

typedef struct {
    char base[0x10];
    void *vtbl;
} Obj284F50;

typedef struct {
    char base[0xC8];
    s32 fC8;
} Model;

extern void FUN_0027e0d8(void *self, Actor *actor, s32 kind);
extern void *FUN_00176f38(char *name, char *sub, s32 warn);
extern void *FUN_00346850(void *, void *, s32, void *, void *, void *);
extern char D_003BF428[];
extern char D_003E4598[];
extern char D_003E45A8[];
extern char D_003E45B8[];
extern char FUN_00395ac0[];
extern char FUN_003887f0[];

#define VENT(o, k) (&(o)->vtbl[k])
#define VTHIS(o, e) ((char *)(o) + (e)->d)

static inline Actor *sub(Actor *a)
{
    VE *e = VENT(a, 39);
    return ((Actor *(*)(void *))e->f)(VTHIS(a, e));
}

static inline void vcall_p(Actor *o, s32 k, void *p)
{
    VE *e = VENT(o, k);
    ((void (*)(void *, void *))e->f)(VTHIS(o, e), p);
}

static inline void vcall_f(Actor *o, s32 k, f32 v)
{
    VE *e = VENT(o, k);
    ((void (*)(void *, f32))e->f)(VTHIS(o, e), v);
}

static inline Model *dcast(Actor *p)
{
    VT0 *vt = (VT0 *)p->vtbl;
    return FUN_00346850(vt->ti, FUN_00395ac0, 1, (char *)p + vt->off, FUN_003887f0, p);
}

Obj284F50 *FUN_00284f50(Obj284F50 *self, Actor *actor, s32 kind)
{
    void *a;
    void *b;

    FUN_0027e0d8(self, actor, kind);
    self->vtbl = D_003BF428;
    a = FUN_00176f38(D_003E4598, D_003E45A8, 1);
    b = FUN_00176f38(D_003E4598, D_003E45B8, 1);
    if (actor) {
        vcall_p(sub(actor), 3, a);
        vcall_p(sub(actor), 5, b);
        vcall_f(actor, 16, 2.5f);
        dcast(actor)->fC8 = 1;
    }
    return self;
}
