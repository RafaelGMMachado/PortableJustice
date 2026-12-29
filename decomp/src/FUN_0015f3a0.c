#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Obj3f7540 {
    VEnt *vtable;
} Obj3f7540;

typedef struct Key1a74d8 {
    s32 w[4];
} Key1a74d8;

extern Obj3f7540 *D_003F7540;
extern char D_003CDC88[];
extern char D_00575A18[];

extern void gads_manager_create(void);
extern Key1a74d8 *string_key_make(Key1a74d8 *, const char *);
extern char *lib_strcpy(char *, const char *);

typedef s32 (*CountFn)(void *, Key1a74d8 *);
typedef const char *(*TextFn)(void *, Key1a74d8 *, s32);

static inline Obj3f7540 *get_instance(void) {
    if (D_003F7540 == 0) {
        gads_manager_create();
    }
    return D_003F7540;
}

void level_select_by_index(s32 index) {
    Key1a74d8 a;
    Key1a74d8 b;
    Obj3f7540 *o = get_instance();
    VEnt *e = &o->vtable[20];
    void *obj = (char *) o + e->delta;

    string_key_make(&a, D_003CDC88);
    if (index < ((CountFn) e->fn)(obj, &a)) {
        char *dst = D_00575A18;
        Obj3f7540 *o2 = get_instance();
        VEnt *e2 = &o2->vtable[24];
        void *obj2 = (char *) o2 + e2->delta;

        string_key_make(&b, D_003CDC88);
        lib_strcpy(dst, ((TextFn) e2->fn)(obj2, &b, index));
    }
}
