#include "../include/function_names.h"
#include "../include/common.h"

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
    s32 c;
    s16 x10;
    s16 x12;
};
struct Id {
    s32 a;
    s32 b;
};
struct Tbl;
extern char D_003B57D8[];
struct Tbl *FUN_0019d8e0(void);
void *FUN_00380ef8(void *);
void *FUN_0019db60(struct Tbl *, void *);
void ScriptFunction_construct_0019d028(struct Derived *, struct Base *);
void ScriptFunction_destroy(void *, s32);

static inline s32 same(struct Id *p, struct Id *q)
{
    return p->b == q->b && p->a == q->a;
}

s32 FUN_002cb230(void *self, char *name)
{
    struct Derived x;
    struct Base tmp;
    struct Tbl *t;
    void *o;
    struct Base *tp = &tmp;
    struct Id *id;
    s32 r = 0;

    t = FUN_0019d8e0();
    o = FUN_0019db60(t, VCALL(FUN_00380ef8(VCALL(VCALL(self, 0x140), 0x10)), 0x30));
    {
        char *o_ = (char *)o;
        VE *e_ = VENT(o_, 8);
        ((void (*)(struct Base *, char *, char *))e_->f)(tp, o_ + e_->d, name);
    }
    ScriptFunction_construct_0019d028(&x, tp);
    x.vt = D_003B57D8;
    
    x.c = 0;
    x.x12 = 0;
    ScriptFunction_destroy(tp, 2);
    id = (struct Id *)VCALL(VCALL(VCALL(self, 0x120), 0x48), 0x28);
    if (same(id, (struct Id *)&x))
        r = ((struct Derived *)id)->c == x.c;
    x.vt = D_003B57D8;
    ScriptFunction_destroy(&x, 2);
    return r;
}
