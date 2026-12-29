/* Grava uma categoria num buffer: nome, dimensoes e textos, trocando cada ponteiro pelo registro do
   texto no pool (textos repetidos nao ocupam espaco de novo). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Pool;
typedef struct { u8 *str; } Name;
typedef struct { u8 pad00[4]; u32 count; u8 pad08[0xC]; } List;
typedef struct { s32 type; s32 pad04; void *value; } Entry;
typedef struct {
    u8 pad00[4];
    void *name;     /* +4 */
    s32 numA;       /* +8 */
    s32 numB;       /* +0xC */
    List a;         /* +0x10 */
    List b;         /* +0x24 */
    List c;         /* +0x38 */
} Category;

extern Pool *D_003F81D0;
extern s32 D_003F74E0;
asm(".extern D_003F74E0, 4");

extern void string_manager_create(void);
extern void FUN_003863a0(u8 **cursor, const void *str);
extern void FUN_003863f8(u8 **cursor, const void *str);
extern void **FUN_00384ea8(List *list, u32 index);
extern Entry *FUN_00384ee0(List *list, u32 index);

static inline Pool *pool(void)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    return D_003F81D0;
}

static inline Name *pool_add(u8 *str, s32 flag)
{
    Pool *p = pool();
    struct VEnt *e = &p->vt[8];

    return ((Name *(*)(void *, u8 *, s32))e->fn)((char *)p + e->delta, str, flag);
}

static inline Name *pool_add_wide(u8 *str)
{
    Pool *p = pool();
    struct VEnt *e = &p->vt[9];

    return ((Name *(*)(void *, u8 *))e->fn)((char *)p + e->delta, str);
}

static inline Name *intern(u8 **cursor, const void *str)
{
    u8 *start = *cursor;
    u8 *end = start;
    Name *n;

    FUN_003863a0(&end, str);
    n = pool_add(start, 0);
    if (n->str == start)
        *cursor = end;
    start = (u8 *)n;
    return (Name *)start;
}

static inline Name *intern_wide(u8 **cursor, const void *str)
{
    u8 *end = *cursor;
    u8 *start = (u8 *)(((__SIZE_TYPE__)end & 1) + (__SIZE_TYPE__)end);
    Name *n;

    FUN_003863f8(&end, str);
    n = pool_add_wide(start);
    if (n->str != start && n->str != start + 1)
        end = *cursor;
    else
        *cursor = end;
    start = (u8 *)n;
    return (Name *)start;
}

typedef struct { s32 v; } __attribute__((packed)) Word;

static inline void put(u8 **cursor, const Word *src)
{
    *(Word *)*cursor = *src;
    *cursor += 4;
}

u8 *FUN_0015b568(void *self, Category *cat, u8 *buf, u32 *size)
{
    char scratch[0x40];
    u8 *cursor = buf;
    s32 i;
    s32 cells;

    scratch[0] = 0;
    cat->name = intern(&cursor, cat->name);
    put(&cursor, (const Word *)&cat->numA);
    put(&cursor, (const Word *)&cat->numB);
    for (i = 0; i < cat->numA; i++) {
        Name *n = intern(&cursor, *FUN_00384ea8(&cat->a, i));

        *FUN_00384ea8(&cat->a, i) = n;
    }
    for (i = 0; i < cat->numB; i++) {
        Name *n = intern(&cursor, *FUN_00384ea8(&cat->b, i));

        *FUN_00384ea8(&cat->b, i) = n;
    }
    cells = cat->numA * cat->numB;
    for (i = 0; i < cells; i++) {
        switch (FUN_00384ee0(&cat->c, i)->type) {
        case 0:
            break;
        case 1:
            D_003F74E0 += 4;
            break;
        case 2: {
            Name *n = intern(&cursor, FUN_00384ee0(&cat->c, i)->value);

            FUN_00384ee0(&cat->c, i)->value = n;
            break;
        }
        case 3: {
            {
            Name *n = intern_wide(&cursor, FUN_00384ee0(&cat->c, i)->value);

            FUN_00384ee0(&cat->c, i)->value = n;
            }
            break;
        }
        }
    }
    if (size != 0)
        *size = cursor - buf;
    return cursor;
}
