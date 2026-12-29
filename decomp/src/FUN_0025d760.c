/* Comando de script: a animação args[3] do banco args[2] é a atual? Irmã: FUN_0025d570. */
#include "../include/function_names.h"
asm(".extern D_003F9228, 4");
#include "../include/common.h"

/* 0x10 bytes no quadro (sp+0x00); só o ponteiro é usado aqui. */
typedef struct {
    /* 0x00 */ void *p;
    u8 pad04[0x10 - 0x04];
} Handle;

typedef struct { char buf[0x110]; } Str;

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    /* 0x00 */ s16 delta;
    /* 0x02 */ s16 pad;
    /* 0x04 */ void *(*fn)();
} VEnt;

typedef struct { VEnt *vt; } VObj;

/* Retorno por valor da chamada virtual (sp+0x250). */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} Ret;

/* Valor derivado (sp+0x230): cópia da base, vtable D_003B57D8 e campos próprios. */
typedef struct {
    /* 0x00 */ s32 x0;
    /* 0x04 */ s32 x4;
    /* 0x08 */ void *vt;
    /* 0x0C */ s32 xC;
    /* 0x10 */ s16 x10;
    /* 0x12 */ s16 x12;
    u8 pad14[0x20 - 0x14];
} Val;

extern char D_003B57D8[];
extern char D_003F9228[4];

extern void FUN_00393d30(Handle *, s32);
extern VObj *FUN_00393d48(Handle *);
extern void FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d248(Str *);
extern void FUN_0019d250(Str *, char *);
extern char *lib_strchr(char *, s32);
extern void *FUN_0019d8e0(void);
extern VObj *FUN_0019db60(void *, char *);
extern void ScriptFunction_construct_0019d028(Val *, Ret *);
extern void ScriptFunction_destroy(void *, s32);

#define VTHIS(o, n) ((void *)((char *)(o) + (o)->vt[n].delta))

static inline void str_set(Str *s, void *ctx, s32 v)
{
    FUN_0019d198(s, ctx, v);
}

static inline void str_cut(Str *s)
{
    char *dot = lib_strchr(s->buf, '.');

    if (dot != 0) {
        *dot = 0;
    }
}

static inline void str_cat(Str *s, char *x)
{
    FUN_0019d250(s, x);
}

static inline char *val_init(Val *v, Ret *r)
{
    char *vt;

    ScriptFunction_construct_0019d028(v, r);
    vt = D_003B57D8;
    v->xC = 0;
    v->vt = vt;
    v->x12 = 0;
    return vt;
}

static inline s32 base_eq(Val *a, Val *b)
{
    return a->x4 == b->x4 && a->x0 == b->x0;
}

static inline s32 val_eq(Val *a, Val *b)
{
    return base_eq(a, b) && a->xC == b->xC;
}

static inline void val_dtor(Val *v, char *vt)
{
    v->vt = vt;
    ScriptFunction_destroy(v, 2);
}

static inline VObj *vget(VObj *o, s32 n)
{
    return o->vt[n].fn(VTHIS(o, n));
}

static inline Val *current(VObj *o, s32 n)
{
    return (Val *)vget(vget(vget(o, 36), n), 5);
}

s32 FUN_0025d760(void *ctx, u32 *args)
{
    Handle h;
    Str name;
    Str anim;
    Val val;
    Ret ret;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        VObj *o;
        VEnt *e;
        char *self;
        Ret *pr;
        char *vt;

        str_set(&name, ctx, args[2]);
        str_cut(&name);
        str_cat(&name, D_003F9228);
        FUN_0019d198(&anim, ctx, args[3]);
        pr = &ret;
        o = FUN_0019db60(FUN_0019d8e0(), FUN_0019d248(&name));
        e = &o->vt[1];
        self = (char *)o + e->delta;
        e->fn(pr, self, FUN_0019d248(&anim));
        vt = val_init(&val, &ret);
        ScriptFunction_destroy(&ret, 2);
        if (val_eq(current(FUN_00393d48(&h), 10), &val)
            || val_eq(current(FUN_00393d48(&h), 11), &val)) {
            val_dtor(&val, vt);
            return 1;
        }
        val_dtor(&val, vt);
    }
    return 0;
}
