/* FUN_001f7ac8: construtor de um emissor com 5 entradas e um handle. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s32 a, b; char data[0x30]; } Item;
typedef struct {
    s32 f0;
    s32 f4;
    char pad08[8];
    s32 f10;
    char pad14[4];
    s32 f18;
    Item items[5];  /* 0x1C */
    s32 h134;       /* handle */
    s32 f138;
    s32 f13C;
} Obj;

extern void *lib_memset(void *dst, s32 value, s32 size);
extern void FUN_00383760(Item *dst, V3 *a, V3 *b);
extern s32 handle_set(void *h, s32 obj);
extern void FUN_001f7c10(Obj *o, s32 h, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s16 a7);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void item_init(Item *p)
{
    V3 a;
    V3 b;

    p->a = 0;
    p->b = 0;
    lib_memset(p->data, 0, 0x30);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(p, &a, &b);
}

Obj *FUN_001f7ac8(Obj *self, s32 h, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s16 a7)
{
    Item *p;
    s32 n;

    self->f0 = -1;
    self->f4 = -1;
    self->f10 = 0;
    self->f18 = 0;
    p = self->items;
    n = 4;
    do {
        item_init(p);
        p++;
        n--;
    } while (n != -1);
    self->h134 = 0;
    handle_set(&self->h134, 0);
    self->f138 = 0;
    self->f13C = 0;
    FUN_001f7c10(self, h, a2, a3, a4, a5, a6, a7);
    return self;
}
