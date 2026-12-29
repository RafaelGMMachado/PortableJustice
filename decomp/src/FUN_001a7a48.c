/* Busca de um recurso por nome, com cache por endereco do nome. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; s32 (*fn)(void *); };

typedef struct { const struct VEnt *vt; s32 pad; s64 id; } IdKey;
typedef struct { const struct VEnt *vt; const char *name; } NameKey;

typedef struct IdNode { u8 pad[8]; s64 id; char **value; struct IdNode *next; } IdNode;
typedef struct NameNode { u8 pad[4]; const char *name; char **value; struct NameNode *next; } NameNode;

typedef struct { IdNode **buckets; u32 n; u32 count; u8 pad[0x28]; s32 probe; } IdMap;
typedef struct { NameNode **buckets; u32 n; u32 count; u8 pad[0x28]; s32 probe; } NameMap;

typedef struct { const struct VEnt *vt; NameMap names; u8 pad[0x40]; IdMap cache; } Manager;

extern const struct VEnt D_003B7518[];
extern const struct VEnt D_003B7548[];

extern void *IHashKey_construct(void *key);
extern void FUN_0038b050(IdMap *map);
extern s32 lib_strcasecmp(const char *a, const char *b);
extern void FUN_0038b380(IdMap *map, IdKey *key, char ***value);

static inline u32 key_hash(const struct VEnt *vt, void *key)
{
    return ((u32 (*)(void *))vt[1].fn)((char *)key + vt[1].delta);
}

static inline s32 cached_type(Manager *self)
{
    const struct VEnt *e = &self->vt[23];
    return e->fn((char *)self + e->delta);
}

static inline void idkey_init(IdKey *k, s64 id)
{
    IHashKey_construct(k);
    k->vt = D_003B7548;
    k->id = id;
}

static inline void namekey_init(NameKey *k, const char *name)
{
    IHashKey_construct(k);
    k->vt = D_003B7518;
    k->name = name;
}

static inline s32 id_equal(IdNode *node, IdKey *key)
{
    return node->id == key->id;
}

static inline s32 name_equal(NameNode *node, NameKey *key)
{
    return lib_strcasecmp(node->name, key->name) == 0;
}

static inline s32 id_find(IdMap *map, IdKey *key, char ***out)
{
    u32 h = key_hash(key->vt, key) % map->n;
    IdNode *first = map->buckets[h];
    IdNode *node;

    if (map->probe) {
        u32 i = h;

        node = first;
        do {
            if (node && id_equal(node, key)) {
                *out = node->value;
                return 1;
            }
            i = (i + 1) % map->n;
            node = map->buckets[i];
        } while (node && i != h);
    }
    for (; first; first = first->next) {
        if (id_equal(first, key)) {
            *out = first->value;
            return 1;
        }
    }
    return 0;
}

static inline s32 name_find(NameMap *map, NameKey *key, char ***out)
{
    u32 h = key_hash(key->vt, key) % map->n;
    NameNode *first = map->buckets[h];
    NameNode *node;

    if (map->probe) {
        u32 i = h;

        node = first;
        do {
            if (node && name_equal(node, key)) {
                *out = node->value;
                return 1;
            }
            i = (i + 1) % map->n;
            node = map->buckets[i];
        } while (node && i != h);
    }
    for (; first; first = first->next) {
        if (name_equal(first, key)) {
            *out = first->value;
            return 1;
        }
    }
    return 0;
}

static inline void cache_trim(IdMap *map)
{
    if (map->count > 0x32)
        FUN_0038b050(map);
}

char **StringManagerImpl_v1(Manager *self, const char *name)
{
    union { IdKey id; NameKey name; } key;
    IdKey added;
#ifdef __mips__
    s32 none;
#else
    s32 none = 0;
#endif
    char **result;

    if (name == 0)
        return 0;
    do {
        result = 0;
    } while (0);
    if (cached_type(self) == 1) {
        idkey_init(&key.id, (s64)(__PTRDIFF_TYPE__)name);
        if (id_find(&self->cache, &key.id, &result) == 1) {
            if (lib_strcasecmp(name, *result) == (none = 0)) {
                key.id.vt = D_003B7548;
                return result;
            }
            result = 0;
        }
        key.id.vt = D_003B7548;
    }
    if (cached_type(self) != none)
        cache_trim(&self->cache);
    namekey_init(&key.name, name);
    if (name_find(&self->names, &key.name, &result) == 1) {
        if (cached_type(self) == 1) {
            idkey_init(&added, (s64)(__PTRDIFF_TYPE__)name);
            FUN_0038b380(&self->cache, &added, &result);
            added.vt = D_003B7548;
        }
    }
    key.name.vt = D_003B7518;
    return result;
}
