#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

typedef struct { u16 id; u16 count; } Item;

extern Item D_00575DD0[];
#ifdef __mips__
extern Item D_00575DCC[]; /* endereco de D_00575DD0[-1], como no original */
#define ITEMS_PREV D_00575DCC
#else
#define ITEMS_PREV (D_00575DD0 - 1)
#endif
extern s32 D_003FAD8C;
extern char D_003D0070[], D_003D00C8[], D_003D00E8[];
extern void debug_print(s32 level, const char *fmt, ...);
extern s32 lib_strcmp(const char *a, const char *b);

static inline s32 row_count(void)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[20];
    char *p = (char *)o + e->delta;
    Str a;

    string_key_make(&a, D_003D0070);
    return ((s32 (*)(void *, Str *))e->fn)(p, &a);
}

static inline const char *row_name(s32 row)
{
    Obj *o = datamgr();
    struct VEnt *e = &o->vt[24];
    char *p = (char *)o + e->delta;
    Str a;

    string_key_make(&a, D_003D0070);
    return ((const char *(*)(void *, Str *, s32))e->fn)(p, &a, row);
}

void FUN_00171798(const char *name)
{
    s32 row, rows;
    s32 i, j;

    debug_print(1, D_003D00C8, name);
    rows = row_count();
    row = 0;
    if (rows > 0) {
        do {
            if (lib_strcmp(row_name(row), name) == 0)
                break;
            row++;
        } while (row < rows);
    }
    for (i = 0; i < D_003FAD8C; i++) {
        if (D_00575DD0[i].id == row) {
            if (--D_00575DD0[i].count == 0) {
                for (j = i + 1; j < D_003FAD8C; j++)
                    *(ITEMS_PREV + j) = *(ITEMS_PREV + j + 1);
                D_003FAD8C--;
                D_00575DD0[D_003FAD8C].count = 0;
                D_00575DD0[D_003FAD8C].id = 0;
            }
            return;
        }
    }
    debug_print(2, D_003D00E8, name);
}
