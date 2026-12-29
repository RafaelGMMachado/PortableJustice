/* Registra o item num dos dois mapas (permanente ou temporario), conforme o campo +4 dele. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { const void *vt; u32 id; } __attribute__((aligned(16))) Key;
typedef struct { u32 id; s32 temporary; } Item;

extern char D_003B74E8[];
extern char D_003B7518[];

extern void IHashKey_construct(Key *key);
extern void FUN_0038b508(void *map, Key *key);
extern void FUN_0038b640(void *map, Key *key, Item **value);
extern void FUN_0038b7c8(void *map, Key *key);
extern void FUN_0038b900(void *map, Key *key, Item **value);
extern void FUN_0038ba88(void *list, Item **value);

static inline void key_a(Key *k, u32 id)
{
    IHashKey_construct(k);
    k->id = id;
    k->vt = D_003B74E8;
}

static inline void key_b(Key *k, u32 id)
{
    IHashKey_construct(k);
    k->id = id;
    k->vt = D_003B7518;
}


void StringManagerImpl_v10(Obj *self, Item *item)
{
    Key a, b, tmp;

    key_a(&a, item->id);
    key_b(&b, item->id);
    if (item->temporary != 0) {
        void *map;
        Item *value;

        key_a(&tmp, item->id);
        map = (char *)self + 0x40;
        FUN_0038b508(map, &tmp);
        value = item;
        FUN_0038b640(map, &tmp, &value);
        tmp.vt = D_003B74E8;
    } else {
        void *map;
        Item *value;
        struct VEnt *e;

        key_b(&tmp, item->id);
        map = (char *)self + 4;
        FUN_0038b7c8(map, &tmp);
        value = item;
        FUN_0038b900(map, &tmp, &value);
        e = &self->vt[23];
        if (((s32 (*)(void *))e->fn)((char *)self + e->delta) != 0)
            FUN_0038ba88((char *)self + 0x7C, &value);
        tmp.vt = D_003B7518;
    }
    b.vt = D_003B7518;
    a.vt = D_003B74E8;
}
