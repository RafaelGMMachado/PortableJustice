/* Descarrega a categoria pelo nome: confere cada combinacao no mapa, apaga a categoria e tira da lista.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 pad00[4]; u32 count; u8 pad08[0xC]; } List;
typedef struct { const char *str; } Name;
typedef struct { u8 pad00[4]; Name *name; s32 nItems; s32 nExtras; List items; List extras; } Category;
typedef struct { u8 pad00[4]; List cats; u8 map[4]; } Self;
typedef struct { u32 data[4]; } Timer;
typedef struct { s32 w[4]; } Str;
typedef struct { s32 w[8]; } Key;

extern char D_003CC9D0[];
extern void StopWatch_construct(Timer *t);
extern void StopWatch_destroy(Timer *t, s32 flags);
extern void FUN_00196880(Timer *t);
extern void FUN_001968b0(Timer *t);
extern Category **FUN_00384f10(List *list, u32 index);
extern Name **FUN_00384ea8(List *list, u32 index);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern void lib_strncpy(char *dst, const char *src, u32 n);
extern void CellHashKey_construct(Key *key);
extern void string_key_make(Str *str, const char *text);
extern void FUN_0015e6d8(Key *key, Str *a, Str *b, Str *c);
extern s32 FUN_00385488(void *map, Key *key);
extern void FUN_0015e1e0(Category *c, s32 flags);
extern void FUN_00385588(List *list, u32 index);
extern void debug_print(s32 channel, const char *fmt, ...);

static inline u32 list_size(List *list)
{
    return list->count;
}

static inline const char *entry_name(List *list, u32 index)
{
    return (*FUN_00384ea8(list, index))->str;
}

s32 GadsManagerImpl_v3(Self *self, const char *name)
{
    Category *cat = 0;
    u32 i;

    for (i = 0; i < list_size(&self->cats); i++) {
        if (lib_strcasecmp((*FUN_00384f10(&self->cats, i))->name->str, name) == 0) {
            cat = *FUN_00384f10(&self->cats, i);
            break;
        }
    }
    if (cat == 0) {
        return 0;
    }
    {
        char buf[0x100];
        Timer timer;
        s32 a;
        s32 b;

        lib_strncpy(buf, name, 0xFE);
        buf[0xFE] = 0;
        StopWatch_construct(&timer);
        FUN_00196880(&timer);
        for (a = 0; a < cat->nItems; a++) {
            for (b = 0; b < cat->nExtras; b++) {
                Key key;
                Str x;
                Str y;
                Str z;

                CellHashKey_construct(&key);
                string_key_make(&x, cat->name->str);
                string_key_make(&y, entry_name(&cat->items, a));
                string_key_make(&z, entry_name(&cat->extras, b));
                FUN_0015e6d8(&key, &x, &y, &z);
                if (FUN_00385488(self->map, &key) == 0) {
                    const char *n = cat->name->str;

                    debug_print(0x800, D_003CC9D0, n, entry_name(&cat->items, a),
                                 entry_name(&cat->extras, b));
                }
            }
        }
        if (cat != 0) {
            FUN_0015e1e0(cat, 3);
        }
        FUN_001968b0(&timer);
        FUN_00385588(&self->cats, i);
        StopWatch_destroy(&timer, 2);
    }
    return 1;
}
