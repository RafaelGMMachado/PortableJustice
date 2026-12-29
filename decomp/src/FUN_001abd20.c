#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vtable; } Obj;
typedef struct Str { s32 w[4]; } Str;
extern Obj *D_003F7540;
extern char *D_003A68E8[];
extern char D_003D4AC0[];
extern char D_003D4AD8[];
extern void gads_manager_create(void);
extern Str *string_key_make(Str *, const char *);
typedef f32 (*ShowFn)(void *, Str *, Str *, Str *);

static inline Obj *get_instance(void) {
    if (D_003F7540 == 0) {
        gads_manager_create();
    }
    return D_003F7540;
}

static inline f32 show(const char *title, const char *msg, const char *extra) {
    Str a, b, c;
    Obj *o = get_instance();
    VEnt *e = &o->vtable[10];
    void *obj = (char *) o + e->delta;

    string_key_make(&a, title);
    string_key_make(&b, msg);
    string_key_make(&c, extra);
    asm("" : : "r"(extra));
    return ((ShowFn) e->fn)(obj, &a, &b, &c);
}

f32 FUN_001abd20(s32 n) {
    s32 i = 20;
    if (n <= 19) i = n + 1;
    return show(D_003D4AC0, D_003A68E8[i], D_003D4AD8);
}
