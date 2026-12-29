#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef void *(*VF)();
typedef struct { s16 d; s16 i; VF f; } VE;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL(o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); (void *)e_->f(o_ + e_->d); })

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
struct Tbl;
extern char D_003B57F0[];
struct Tbl *FUN_0019d8e0(void);
void *FUN_00380ef8(void *);
void *FUN_0019db60(struct Tbl *, void *);
void ScriptFunction_construct_0019d028(struct Derived *, struct Base *);
void ScriptFunction_destroy(void *, s32);

void FUN_002cae10(void *self, char *name)
{
    struct Derived x;
    struct Base tmp;
    struct Tbl *t;
    void *o;
    struct Base *tp = &tmp;
    s32 k = 19;

    t = FUN_0019d8e0();
    o = FUN_0019db60(t, VCALL(FUN_00380ef8(VCALL(VCALL(self, 0x140), 0x10)), 0x30));
    {
        char *o_ = (char *)o;
        VE *e_ = VENT(o_, 8);
        ((void (*)(struct Base *, char *, char *))e_->f)(tp, o_ + e_->d, name);
    }
    ScriptFunction_construct_0019d028(&x, tp);
    x.vt = D_003B57F0;
    x.x12 = 0;
    x.x14 = 0;
    x.x16 = k;
    ScriptFunction_destroy(tp, 2);
    {
        char *o_ = (char *)VCALL(VCALL(self, 0x120), 0x38);
        VE *e_ = VENT(o_, 0x30);
        ((void (*)(char *, void *, s32))e_->f)(o_ + e_->d, self, 0x400000);
    }
    {
        char *o_ = (char *)VCALL(VCALL(self, 0x120), 0x38);
        VE *e_ = VENT(o_, 0x48);
        ((void (*)(char *, struct Derived *))e_->f)(o_ + e_->d, &x);
    }
    x.vt = D_003B57F0;
    ScriptFunction_destroy(&x, 2);
}
