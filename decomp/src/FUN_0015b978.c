/* Troca cada nome da categoria pela copia internada no carregador (D_003F81D0). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { u8 pad00[4]; u32 count; u8 pad08[0xC]; } List;
typedef struct { s32 type; s32 pad04; const char *value; } Param;
typedef struct {
    u8 pad00[4];
    const char *name;
    s32 nItems;
    s32 nExtras;
    List items;
    List extras;
    List params;
} Category;

extern Obj *D_003F81D0;
extern void string_manager_create(void);
extern const char **FUN_00384ea8(List *list, u32 index);
extern Param *FUN_00384ee0(List *list, u32 index);

static inline Obj *loader(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline const char *intern(const char *text)
{
    Obj *o = loader();
    struct VEnt *e = &o->vt[8];

    return ((const char *(*)(void *, const char *, s32))e->fn)((char *)o + e->delta, text, 0);
}

static inline const char *resolve(Obj *o, const char *text)
{
    struct VEnt *e = &o->vt[9];

    return ((const char *(*)(void *, const char *))e->fn)((char *)o + e->delta, text);
}

static inline u32 list_size(List *list)
{
    return list->count;
}

void GadsManagerImpl_v38(void *unused, Category *cat)
{
    s32 i;
    u32 j;

    cat->name = intern(cat->name);
    for (i = 0; i < cat->nItems; i++) {
        *FUN_00384ea8(&cat->items, i) = intern(*FUN_00384ea8(&cat->items, i));
    }
    for (i = 0; i < cat->nExtras; i++) {
        *FUN_00384ea8(&cat->extras, i) = intern(*FUN_00384ea8(&cat->extras, i));
    }
    for (j = 0; j < list_size(&cat->params); j++) {
        Param *p = FUN_00384ee0(&cat->params, j);

        switch (p->type) {
        case 2:
            p->value = intern(p->value);
            break;
        case 3:
            p->value = resolve(loader(), p->value);
            break;
        }
    }
}
