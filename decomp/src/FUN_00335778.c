#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern char D_003EE120[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern s32 lib_strcasecmp(const char *a, const char *b);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline s32 count(void)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[20];
    char *p = (char *)o + e->delta;
    Str a;

    string_key_make(&a, D_003EE120);
    return ((s32 (*)(void *, Str *))e->fn)(p, &a);
}

static inline const char *get(s32 i)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[24];
    char *p = (char *)o + e->delta;
    Str a;

    string_key_make(&a, D_003EE120);
    return ((const char *(*)(void *, Str *, s32))e->fn)(p, &a, i);
}

s32 FUN_00335778(const char *name)
{
    s32 n = count();
    s32 i;

    for (i = 0; i < n; i++) {
        if (lib_strcasecmp(get(i), name) == 0) {
            return i;
        }
    }
    return 0;
}
