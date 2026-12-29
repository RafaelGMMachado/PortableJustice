/* Comando de script: desativa os objetos vivos que casam com o nome. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Str { char s[0x104]; } Str;
typedef struct Args { s32 x0; s32 a; } Args;
typedef struct Vm Vm;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

extern char D_003C82D0[];

extern Str *FUN_0019d198(Str *out, Vm *vm, s32 arg);
extern char *FUN_0019d240(Str *s);
extern char *FUN_0019d248(Str *s);
extern void FUN_00184030(char *name, Obj **out, s32 max);
extern s64 actor_get_flags(Obj *o);
extern void FUN_00188fd0(Obj *o, s64 flags);
extern void debug_print(s32 level, char *fmt, ...);

static inline Obj *vget(Obj *o, s32 i) {
    VEnt *e = &o->vt[i];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_speed(Obj *o, f32 v) {
    VEnt *e = &o->vt[10];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline void notify(Obj *o, Obj *who, s32 ev) {
    VEnt *e = &o->vt[5];
    ((void (*)(void *, Obj *, s32))e->fn)((char *)o + e->delta, who, ev);
}

s32 script_killMonster(Vm *vm, Args *args) {
    Str name;
    Obj *list[512];
    s32 i;

    FUN_0019d198(&name, vm, args->a);
    FUN_00184030(FUN_0019d240(&name), list, 512);
    for (i = 0; list[i] != 0; i++) {
        if (!(actor_get_flags(list[i]) & 0x800000)) {
            FUN_00188fd0(list[i], actor_get_flags(list[i]) | 0x02800200);
            set_speed(vget(list[i], 41), 0.0f);
            notify(vget(vget(list[i], 36), 7), list[i], 0x12);
        }
    }
    if (i == 0) {
        debug_print(4, D_003C82D0, FUN_0019d248(&name));
    }
    return 0;
}
