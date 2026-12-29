#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Base {
    u8 pad0[8];
    char *vt;          /* 0x8 */
} Base;

typedef struct Text {
    Base base;
    u16 fC;            /* 0xC */
    u16 fE;            /* 0xE */
    u8 f10;            /* 0x10 */
} Text;

typedef struct Src {
    u8 pad0[0xC];
    s32 fC;            /* 0xC */
} Src;

asm(".extern D_003FB978, 4");
extern s32 D_003FB978;
extern Text D_006C7630;
extern char D_003B57F0[];
extern void FUN_00266930(void);
extern void lib_atexit(void (*)(void));
extern void ScriptFunction_construct_0019d000(Base *);
extern void ScriptFunction_construct_0019d028(Base *, Base *);
extern void ScriptFunction_destroy(Base *, s32);
extern void FUN_0019d0c0(Base *, Base *);

static inline void text_init(Text *t, s32 kind)
{
    t->base.vt = D_003B57F0;
    t->fC = 0;
    t->fE = 0;
    t->f10 = kind;
}

static inline void text_copy(Text *t, Base *src, s32 kind)
{
    ScriptFunction_construct_0019d028(&t->base, src);
    text_init(t, kind);
}

static inline void text_assign(Text *d, Text *s)
{
    FUN_0019d0c0(&d->base, &s->base);
    d->fC = s->fC;
    d->fE = s->fE;
    d->f10 = s->f10;
}

static inline void text_destroy(Text *t)
{
    t->base.vt = D_003B57F0;
    ScriptFunction_destroy(&t->base, 2);
}

Text *NoScriptAction_v10(Src *src)
{
    if (D_003FB978 == 0) {
        ScriptFunction_construct_0019d000(&D_006C7630.base);
        text_init(&D_006C7630, 0);
        D_003FB978 = 1;
        lib_atexit(FUN_00266930);
    }
    {
        Text tmp;
        Base name;

        ScriptFunction_construct_0019d000(&name);
        text_copy(&tmp, &name, src->fC);
        text_assign(&D_006C7630, &tmp);
        text_destroy(&tmp);
        ScriptFunction_destroy(&name, 2);
    }
    return &D_006C7630;
}
