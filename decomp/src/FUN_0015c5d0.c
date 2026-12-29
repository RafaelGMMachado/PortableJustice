/* Descarrega o pacote pelo nome: remove os recursos dele, recolhe o heap e registra o tempo gasto.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { u8 pad00[4]; u32 count; } List;
typedef struct { const char *str; } Name;
typedef struct { Name *package; Name *name; } Item;
typedef struct { struct VEnt *vt; List items; u8 pad0C[0x34]; void *heap; } Self;
typedef struct { u32 data[4]; } Timer;

extern Obj *D_003F81D0;
extern char D_003CC998[];

extern void string_manager_create(void);
extern void StopWatch_construct(Timer *t);
extern void StopWatch_destroy(Timer *t, s32 flags);
extern void FUN_00196880(Timer *t);
extern void FUN_001968b0(Timer *t);
extern f32 FUN_00196908(Timer *t);
extern Item **FUN_00384f10(List *list, u32 index);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern void FUN_0017ce48(void *heap);
extern f64 lib_fptodp(f32 value);
extern void debug_print(s32 channel, const char *fmt, ...);

static inline Obj *loader(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline u32 list_size(List *list)
{
    return list->count;
}

static inline void remove_all(Self *self, const char *name)
{
    u32 i;

    for (i = 0; i < list_size(&self->items); i++) {
        Item *item = *FUN_00384f10(&self->items, i);

        if (lib_strcasecmp(item->package->str, name) == 0) {
            struct VEnt *e = &self->vt[3];

            ((void (*)(void *, const char *))e->fn)((char *)self + e->delta, item->name->str);
            i--;
        }
    }
}

s32 GadsManagerImpl_v2(Self *self, const char *name)
{
    Timer timer;

    {
        Obj *o = loader();
        struct VEnt *e = &o->vt[1];

        ((void (*)(void *, const char *))e->fn)((char *)o + e->delta, name);
    }
    StopWatch_construct(&timer);
    FUN_00196880(&timer);
    remove_all(self, name);
    {
        Obj *o = loader();
        struct VEnt *e = &o->vt[11];

        ((void (*)(void *, const char *, s32))e->fn)((char *)o + e->delta, name, 1);
    }
    FUN_001968b0(&timer);
    {
        Obj *o = loader();
        struct VEnt *e = &o->vt[15];

        ((void (*)(void *))e->fn)((char *)o + e->delta);
    }
    FUN_0017ce48(self->heap);
    FUN_001968b0(&timer);
    debug_print(2, D_003CC998, name, lib_fptodp(FUN_00196908(&timer)));
    StopWatch_destroy(&timer, 2);
    return 1;
}
