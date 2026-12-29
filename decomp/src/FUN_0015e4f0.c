/* Libera os nomes de todas as categorias e esvazia o mapa em +0x18. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { u8 pad00[4]; u32 count; } List;
typedef struct {
    u8 pad00[4];
    void *name;
    u8 pad08[8];
    List items;    /* +0x10 */
    u8 pad18[0xC];
    List extras;   /* +0x24 */
} Category;
typedef struct { u8 pad00[4]; List cats; u8 pad0C[0xC]; u8 map[4]; } Self;

extern Category **FUN_00384f10(List *list, u32 index);
extern void **FUN_00384ea8(List *list, u32 index);
extern Obj *FUN_0038c868(void);
extern void FUN_00385af8(void *map);

static inline u32 list_size(List *list)
{
    return list->count;
}

static inline void release(void *p)
{
    Obj *o = FUN_0038c868();
    struct VEnt *e = &o->vt[14];

    ((void (*)(void *, void *))e->fn)((char *)o + e->delta, p);
}

static inline void release_all(List *list)
{
    u32 i;

    for (i = 0; i < list->count; i++)
        release(*FUN_00384ea8(list, i));
}

void GadsManagerImpl_v34(Self *self)
{
    u32 i;

    for (i = 0; i < list_size(&self->cats); i++) {
        Category *c = *FUN_00384f10(&self->cats, i);

        release_all(&c->items);
        release_all(&c->extras);
        release(c->name);
    }
    FUN_00385af8(self->map);
}
