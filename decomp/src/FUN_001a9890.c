#include "../include/function_names.h"
#include "../include/common.h"

/* Busca o nome no mapa de self e, se faltar, carrega o valor com FUN_001aa188. Nomes sao hipoteses. */

typedef struct { s16 delta; s16 pad; u32 (*fn)(void *self); } Slot;
typedef struct { u8 pad00[8]; Slot hash; } KeyVtbl;
typedef struct { const KeyVtbl *vtbl; const u16 *name; } Key;
typedef struct Value Value;
typedef struct Node {
    s32 pad0;
    const u16 *name;
    Value *value;
    struct Node *next;
} Node;
typedef struct {
    Node **buckets;
    u32 count;
    u8 pad08[0x2C];
    s32 probing;
    u8 pad38[4];
} Map;

extern void IHashKey_construct(Key *key);
extern s32 FUN_001487c0(const u16 *a, const u16 *b);
extern const KeyVtbl D_003B74E8[];

static inline void key_init(Key *k, const u16 *name)
{
    IHashKey_construct(k);
    k->name = name;
    k->vtbl = D_003B74E8;
}

typedef struct { Value *value; Value **out; } Result;


static inline s32 map_find(Map *map, Key *key, Result *r)
{
    u32 index;
    Node *head;
    Value **o;
    u32 (*fn)(void *);
    s32 d;
    u8 *th;
    const KeyVtbl *vt;

    vt = key->vtbl;
    fn = vt->hash.fn;
    d = vt->hash.delta;
    asm("" : "=r"(fn) : "0"(fn));
    th = (u8 *)key + d;
    asm("");
    r->value = 0;
    index = fn(th) % map->count;
    head = map->buckets[index];

    if (map->probing != 0) {
        u32 i = index;
        Node *n = head;

        for (;;) {
            if (n != 0 && FUN_001487c0(n->name, key->name) == 0) {
                o = r->out; *o = n->value;
                return 1;
            }
            i = (i + 1) % map->count;
            n = map->buckets[i];
            if (n == 0 || i == index)
                break;
        }
    }
    while (head != 0) {
        if (FUN_001487c0(head->name, key->name) == 0) {
            o = r->out; *o = head->value;
            return 1;
        }
        head = head->next;
    }
    return 0;
}

typedef struct { u8 pad0[0x40]; Map map; } Self;
extern Value *FUN_001aa188(Self *self, const u16 *name);

Value *StringManagerImpl_v9(Self *self, const u16 *name)
{
    Key key;
    Result r;

    if (name == 0) {
        return 0;
    }
    IHashKey_construct(&key);
    key.name = name;
    asm("" : "=m"(r.value));
    r.out = &r.value;
    asm("" : "=m"(r));
    key.vtbl = D_003B74E8;
    asm("" : "=m"(r.out) : "m"(r.out));
    map_find(&self->map, &key, &r);
    /* Os asm vazios so fixam a ordem de instrucoes do original; nao geram codigo. */
    {
        register Value *v asm("$2");
        v = r.value;
        if (v == 0) {
            v = FUN_001aa188(self, name); r.value = v; asm("" : : "r"(v)); key.vtbl = D_003B74E8; asm volatile(""); return v;
        }
        key.vtbl = D_003B74E8; return v;
    }
}
