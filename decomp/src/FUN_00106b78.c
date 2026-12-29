/* Acrescenta um slot ao fim de um pool de eventos; o tempo é o do slot anterior menos o do seu objeto, mais 2. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 id;
    s32 len;
} Key;

typedef struct {
    Key *key;
    char *link;
    f32 one;
    s32 unk0C;
    f32 unk10;
    s32 unk14;
    f32 time;
    u16 flags;
    u16 unk1E;
} Slot;

typedef struct {
    s32 unk00;
    s8 count;
    s8 max;
    u16 flags;
    Slot slots[1];
} Pool;

extern void debug_print(s32 level, char *fmt, ...);
extern f64 lib_fptodp(f32 v);
extern char D_003C9870[];

Slot *FUN_00106b78(Pool *pool, Key *key, s32 flags)
{
    f32 time;
    f32 len;
    f32 t;
    s32 n;
    Slot *s;

    if (key == 0)
        return 0;
    time = 0.0f;
    len = 0.0f;
    n = pool->count;
    if (n > 0) {
        Slot *p = &pool->slots[n - 1];

        time = p->time;
        len = p->key->len;
    }
    s = &pool->slots[n];
    if (n >= pool->max)
        return 0;
    t = time - len + 2.0f;
    pool->count = (u8)pool->count + 1;
    pool->flags |= flags;
    s->unk1E = 0;
    s->key = key;
    s->time = t;
    debug_print(2, D_003C9870, lib_fptodp(t));
    if (s->link) {
        ((s32 *)s->link)[5] = 0;
        s->link = 0;
    }
    s->flags = flags;
    s->one = 1.0f;
    s->unk10 = 1.0f;
    s->unk0C = 0;
    s->unk14 = 0;
    return s;
}
