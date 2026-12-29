/* Cria uma entrada de tipo 5 no mapa em +0x18, indexada pelos tres nomes internados. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;
typedef struct { u32 id; } Name;
typedef struct { u32 data[8]; } Key;
typedef struct { s32 type; s32 a; s32 b; } Entry;

extern Obj *D_003F81D0;
extern char D_003CCB38[];

extern void string_manager_create(void);
extern void CellHashKey_construct(Key *key);
extern void FUN_0015e6a0(Key *key, u32 a, u32 b, u32 c);
extern Entry *FUN_0017b478(s32 size, const char *tag);
extern void FUN_00385618(void *map, Key *key, Entry **value);

static inline Name *intern(const char *s)
{
    if (D_003F81D0 == 0)
        string_manager_create();
    {
        struct VEnt *e = &D_003F81D0->vt[8];
        return ((Name *(*)(void *, const char *, s32))e->fn)((char *)D_003F81D0 + e->delta, s, 0);
    }
}

static inline Entry *entry_new(void)
{
    Entry *e = FUN_0017b478(sizeof(Entry), D_003CCB38);
    e->type = 5;
    e->a = 0;
    e->b = 0;
    return e;
}

Entry *GadsManagerImpl_v33(void *self, const char *first, const char *second, const char *third)
{
    Name *a = intern(first);
    Name *b = intern(second);
    Name *c = intern(third);
    Key key;
    Entry *value;

    CellHashKey_construct(&key);
    FUN_0015e6a0(&key, a->id, b->id, c->id);
    value = entry_new();
    FUN_00385618((char *)self + 0x18, &key, &value);
    return value;
}
