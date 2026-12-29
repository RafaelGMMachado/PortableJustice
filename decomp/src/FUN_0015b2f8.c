/* Zera todas as referencias ao item nas tres listas da categoria (a terceira a partir de `first`) e
   no campo atual. Nomes sao hipoteses. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 pad00[4]; u32 count; u8 pad08[0xC]; } List;
typedef struct { u8 pad00[8]; void *item; } Entry;
typedef struct {
    u8 pad00[4];
    void *current;  /* +4 */
    s32 numA;       /* +8 */
    s32 numB;       /* +0xC */
    List a;         /* +0x10 */
    List b;         /* +0x24 */
    List c;         /* +0x38 */
} Category;

extern void **FUN_00384ea8(List *list, u32 index);
extern Entry *FUN_00384ee0(List *list, u32 index);

static inline u32 list_size(List *list)
{
    return list->count;
}

void FUN_0015b2f8(Category *self, void *item, u32 first)
{
    s32 i;
    u32 k;

    for (i = 0; i < self->numA; i++) {
        if (*FUN_00384ea8(&self->a, i) == item)
            *FUN_00384ea8(&self->a, i) = 0;
    }
    for (i = 0; i < self->numB; i++) {
        if (*FUN_00384ea8(&self->b, i) == item)
            *FUN_00384ea8(&self->b, i) = 0;
    }
    for (k = first; k < list_size(&self->c); k++) {
        if (FUN_00384ee0(&self->c, k)->item == item)
            FUN_00384ee0(&self->c, k)->item = 0;
    }
    if (self->current != 0 && self->current == item)
        self->current = 0;
}
