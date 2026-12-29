/* FUN_001e5e50: guarda o nome e le dois valores float opcionais dele no banco de dados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 index; void (*fn)(void); } VEnt;
typedef struct { VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef s32 (*HasFn)(void *, Str *, Str *, Str *);
typedef f32 (*GetFn)(void *, Str *, Str *, Str *);

typedef struct {
    char name[0x41];
    s32 valid;
    s32 f48;
    f32 v4C;
    f32 v50;
} Self;

extern Obj *D_003F7540;
extern char D_003F89E0[];
extern char D_003D9570[], D_003D8E20[], D_003D9580[], D_003D8E60[];

extern void gads_manager_create(void);
extern void string_key_make(Str *, const char *);
extern void *lib_strncpy(char *, const char *, u32);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0) gads_manager_create();
    return D_003F7540;
}

static inline f32 getf(Str *a, Str *b, Str *c, const char *row, const char *col, const char *key)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[10];
    char *p = (char *)o + e->delta;

    string_key_make(a, row);
    string_key_make(b, col);
    string_key_make(c, key);
    return ((GetFn)e->fn)(p, a, b, c);
}

#define HAS(r, row, col, key) { \
    Obj *o = datamgr(); \
    VEnt *e = &o->vt[15]; \
    char *p = (char *)o + e->delta; \
    FUN_001a74d8(&a, row); \
    FUN_001a74d8(&b, col); \
    FUN_001a74d8(&c, key); \
    r = ((HasFn)e->fn)(p, &a, &b, &c); }

s32 FUN_001e5e50(Self *self, const char *name)
{
    Str a, b, c;
    Str a1, b1, c1;
    Str a2, b2, c2;
    s32 r;

    lib_strncpy(self->name, name, 0x40);
    self->name[0x40] = 0;
    HAS(r, name, D_003D9570, D_003F89E0);
    if (r) self->v4C = getf(&a1, &b1, &c1, name, D_003D8E20, D_003F89E0);
    else self->v4C = 0.0f;
    HAS(r, name, D_003D9580, D_003F89E0);
    if (r) self->v50 = getf(&a2, &b2, &c2, name, D_003D8E60, D_003F89E0);
    else self->v50 = 0.0f;
    self->valid = 1;
    return 1;
}
