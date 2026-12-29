/* FUN_0025d570: comando de script. Monta o nome (args[2] sem extensão + sufixo D_003F9228),
 * cria o valor a partir de args[3], entrega-o ao objeto do handle e registra erro se vier vazio.
 * Irmãs: FUN_0025d380, FUN_0025d570. */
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

typedef struct {
    u8 pad00[0x2C];
    /* 0x2C */ char *name;
} Owner;

extern char D_003B57D8[];
extern char D_003E1C00[];
extern char D_003F9228[4];

extern void FUN_00393d30(Handle *, s32);
extern Owner *FUN_00393d48(Handle *);
extern void FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d248(Str *);
extern void FUN_0019d250(Str *, char *);
extern char *lib_strchr(char *, s32);
extern void *FUN_0019d8e0(void);
extern VObj *FUN_0019db60(void *, char *);
extern void ScriptFunction_construct_0019d028(Val *, Ret *);
extern void ScriptFunction_destroy(void *, s32);
extern void debug_print(s32, char *, ...);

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

static inline void val_init(Val *v, Ret *r)
{
    ScriptFunction_construct_0019d028(v, r);
    v->xC = 0;
    v->vt = D_003B57D8;
    v->x12 = 0;
}

static inline s32 failed(Val *v)
{
    return v->x4 == 0x7FFFFFFF && v->xC == 0;
}

s32 FUN_0025d570(void *ctx, u32 *args)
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

        str_set(&name, ctx, args[2]);
        str_cut(&name);
        str_cat(&name, D_003F9228);
        FUN_0019d198(&anim, ctx, args[3]);
        pr = &ret;
        o = FUN_0019db60(FUN_0019d8e0(), FUN_0019d248(&name));
        e = &o->vt[1];
        self = (char *)o + e->delta;
        e->fn(pr, self, FUN_0019d248(&anim));
        val_init(&val, &ret);
        ScriptFunction_destroy(&ret, 2);
        {
            VObj *a = (VObj *)FUN_00393d48(&h);
            VObj *b;
            VObj *c;
            void *t;

            t = VTHIS(a, 36);
            b = a->vt[36].fn(t);
            t = VTHIS(b, 11);
            c = b->vt[11].fn(t);
            t = VTHIS(c, 4);
            c->vt[4].fn(t, &val);
        }
        if (failed(&val)) {
            char *fmt = D_003E1C00;
            char *cls = FUN_00393d48(&h)->name;

            debug_print(4, fmt, cls, FUN_0019d248(&name), FUN_0019d248(&anim));
        }
        val.vt = D_003B57D8;
        ScriptFunction_destroy(&val, 2);
    }
    return 0;
}
