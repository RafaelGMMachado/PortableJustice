/* Destrutor da grade: solta os itens dos eixos e das celulas e destroi os tres vetores. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7490, 4");

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { u8 data[0x14]; } Vec;
typedef struct { const char *name; } Info;
typedef struct { s32 type; s32 pad4; void *object; } Cell;
typedef struct {
    s32 unk0;
    Info *info;
    s32 rows;
    s32 cols;
    Vec rowList;
    Vec colList;
    Vec cellList;
} Self;

extern Obj *D_003F81D0;
extern struct { s32 n; } D_003F7490;
extern char D_003F74C8[];
extern char D_003CD070[];
extern char D_003CD0A8[];
extern char D_003CD0C0[];

extern void debug_print(s32 type, const char *message, ...);
extern void string_manager_create(void);
extern void **FUN_00384ea8(Vec *list, s32 index);
extern Cell *FUN_00384ee0(Vec *list, s32 index);
extern void FUN_00386218(Self *self, void *item, s32 index);
extern void DArray_SharedString_destroy(Vec *list, s32 flags);
extern void DArray_GadsQueryResult_destroy(Vec *list, s32 flags);
extern void heap_free(void *self);

static inline Obj *manager(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline void release_axis(Self *self, Vec *list, s32 i)
{
    if (*FUN_00384ea8(list, i) != 0)
        FUN_00386218(self, *FUN_00384ea8(list, i), 0);
}

void FUN_0015e1e0(Self *self, s32 flags)
{
    s32 first[8];
    s32 second[4];
    s32 i;

    D_003F7490.n = 0;
    debug_print(0x20, D_003CD070, self->info != 0 ? self->info->name : D_003F74C8, self);
    {
        Obj *o = manager();
        struct VEnt *e = &o->vt[16];

        ((void (*)(void *, void *, void *, const char *))e->fn)((char *)o + e->delta, first, second, D_003CD0A8);
    }
    for (i = 0; i < self->rows; i++) {
        release_axis(self, &self->rowList, i);
    }
    for (i = 0; i < self->cols; i++) {
        release_axis(self, &self->colList, i);
    }
    for (i = 0; i < self->rows * self->cols; i++) {
        switch (FUN_00384ee0(&self->cellList, i)->type) {
        case 2:
        case 3:
            if (FUN_00384ee0(&self->cellList, i)->object != 0)
                FUN_00386218(self, FUN_00384ee0(&self->cellList, i)->object, i);
            break;
        }
    }
    if (self->info != 0) {
        FUN_00386218(self, self->info, 0);
    }
    {
        Obj *o = manager();
        struct VEnt *e = &o->vt[16];

        ((void (*)(void *, void *, void *, const char *))e->fn)((char *)o + e->delta, first, second, D_003CD0C0);
    }
    D_003F7490.n = 0;
    DArray_GadsQueryResult_destroy(&self->cellList, 2);
    DArray_SharedString_destroy(&self->colList, 2);
    DArray_SharedString_destroy(&self->rowList, 2);
    if (flags & 1) {
        heap_free(self);
    }
}
