/* Comando de script: entrega ao canal args[2] a animação args[4] do banco args[3]. Irmã: FUN_0025d570. */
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

typedef struct {
    u8 pad00[0x2C];
    /* 0x2C */ char *name;
} Owner;

extern char D_003E1C48[];
extern char D_003F9228[4];

extern void FUN_00393d30(Handle *, s32);
extern Owner *FUN_00393d48(Handle *);
extern s32 FUN_001399d8(Owner *, Ret *);
extern s32 FUN_00139630(Owner *, Ret *);
extern void FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d240(Str *);
extern char *FUN_0019d248(Str *);
extern void FUN_0019d250(Str *, char *);
extern char *lib_strchr(char *, s32);
extern void *FUN_0019d8e0(void);
extern VObj *FUN_0019db60(void *, char *);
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

s32 FUN_0025dec8(void *ctx, u32 *args)
{
    Handle h;
    Str name;
    Str anim;
    Ret ret;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    if (h.p != 0) {
        VObj *o;
        VEnt *e;
        char *self;
        Ret *pr;

        str_set(&name, ctx, args[3]);
        str_cut(&name);
        str_cat(&name, D_003F9228);
        FUN_0019d198(&anim, ctx, args[4]);
        pr = &ret;
        o = FUN_0019db60(FUN_0019d8e0(), FUN_0019d248(&name));
        e = &o->vt[1];
        self = (char *)o + e->delta;
        ((void (*)(Ret *, void *, char *))e->fn)(pr, self, FUN_0019d248(&anim));
        if (ret.x4 == 0x7FFFFFFF) {
            char *fmt = D_003E1C48;
            char *cls = FUN_00393d48(&h)->name;

            debug_print(4, fmt, cls, FUN_0019d240(&name), FUN_0019d240(&anim));
        }
        {
            VObj *a = (VObj *)FUN_00393d48(&h);
            VObj *c;

            c = a->vt[40].fn(VTHIS(a, 40));
            switch (args[2]) {
            case 1:
                c->vt[3].fn(VTHIS(c, 3), &ret);
                break;
            case 2:
                FUN_001399d8(FUN_00393d48(&h), &ret);
                break;
            case 3:
                c->vt[5].fn(VTHIS(c, 5), &ret);
                break;
            case 4:
                FUN_00139630(FUN_00393d48(&h), &ret);
                break;
            case 5:
                c->vt[8].fn(VTHIS(c, 8), &ret);
                break;
            case 6:
                c->vt[10].fn(VTHIS(c, 10), &ret);
                break;
            }
            ScriptFunction_destroy(&ret, 2);
        }
    }
    return 0;
}
