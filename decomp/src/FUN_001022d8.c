#include "../include/function_names.h"
#include "../include/common.h"
typedef struct Str { char s[0x104]; } Str;
typedef struct Args { s32 x0; s32 a; s32 b; s32 c; s32 d; s32 e; } Args;
typedef struct Vm Vm;
Str *FUN_0019d198(Str *out, Vm *vm, s32 arg);
char *FUN_0019d240(Str *s);
char *FUN_0019d248(Str *s);
typedef struct VtE { s16 d; s16 pad; void (*fn)(); } VtE;
typedef struct Obj { VtE *vt; char pad[0x1CC]; u64 flags; } Obj;
void FUN_00184030(char *name, Obj **out, s32 max);
typedef struct V3 { f32 x, y, z; } V3;
#define VCALL(o, n, T) ((T) (o)->vt[n].fn)
#define VTHIS(o, n) ((char *) (o) + (o)->vt[n].d)
Obj *FUN_00184158(char *name);
typedef struct Ref { s32 x0; s32 x4; void *vt; } Ref;
typedef struct Item { Ref base; u16 fC; void *vt2; } Item;
typedef struct Mgr { VtE *vt; } Mgr;
Mgr **level_script_get(void);
void *level_script_threads_get(void);
Mgr *FUN_00380ef8(Mgr **p);
void ScriptFunction_construct_0019d028(Ref *o, Ref *src);
void ScriptFunction_destroy(Ref *o, s32 flags);
void FUN_00380d48(void *self, Item *it);
extern char D_003B1948[];
static inline void Item_ctor(Item *self, Ref *src) {
    self->vt2 = D_003B1948;
    ScriptFunction_construct_0019d028(&self->base, src);
    self->fC = 0;
}
static inline void Item_dtor(Item *self) {
    self->vt2 = D_003B1948;
    ScriptFunction_destroy(&self->base, 2);
}

s32 script_addDeferedCall(Vm *vm, Args *args) {
    Str name;
    void *table;
    Mgr *m;
    VtE *e;
    Ref *rp;
    Item it;
    Ref r;

    FUN_0019d198(&name, vm, args->a);
    table = level_script_threads_get();
    rp = &r;
    m = FUN_00380ef8(level_script_get());
    {
        e = &m->vt[1];
        ((void (*)(Ref *, void *, char *)) e->fn)(rp, (char *) m + e->d, FUN_0019d248(&name));
        Item_ctor(&it, rp);
        FUN_00380d48(table, &it);
        Item_dtor(&it);
        ScriptFunction_destroy(rp, 2);
    }
    return 0;
}
