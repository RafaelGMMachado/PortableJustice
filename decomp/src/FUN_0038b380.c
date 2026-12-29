#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s64 __attribute__((mode(DI)));
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct Node Node;
typedef struct {
    s16 delta;             /* 0x0 */
    s16 index;             /* 0x2 */
    u32 (*fn)(void *);     /* 0x4 */
} VEntry;
typedef struct {
    char pad[8];
    VEntry hash;           /* 0x8 */
} VTable;

struct Node {
    VTable *vt;            /* 0x0 */
    s64 id;                /* 0x08 */
    s32 value;             /* 0x10 */
    Node *next;            /* 0x14 */
};

typedef struct Pool Pool;
typedef struct { char pad[0x1C]; } Alloc;

typedef struct {
    Node **tbl;            /* 0x00 */
    u32 count;             /* 0x04 */
    s32 used;              /* 0x08 */
    Alloc alloc;           /* 0x0C */
    Pool *pool;            /* 0x28 */
    s32 f2c;               /* 0x2C */
    s32 replace;           /* 0x30 */
    s32 probe;             /* 0x34 */
} Hash;

extern Node *FUN_0017cbf8(Pool *);
extern Node *LongHashKey_construct(Node *);

static inline u32 key_hash(Node *key)
{
    VEntry *e = &key->vt->hash;
    return e->fn((char *)key + e->delta);
}

static inline Node *node_new(Pool *pool)
{
    Node *p = FUN_0017cbf8(pool);
    if (p)
        p = LongHashKey_construct(p);
    return p;
}

void FUN_0038b380(Hash *self, Node *key, s32 *value)
{
    u32 idx = key_hash(key) % self->count;
    Node *node;

    self->used++;
    if (self->tbl[idx]) {
        if (self->probe) {
            u32 i = (idx + 1) % self->count;
            while (i != idx && self->tbl[i])
                i = (i + 1) % self->count;
            idx = i;
        }
        {
            Node *old = self->tbl[idx];
            if (old && self->replace) {
                old->id = key->id;
                old->value = *value;
                old->next = 0;
                return;
            }
        }
    }
    node = node_new(self->pool);
    node->id = key->id;
    node->value = *value;
    node->next = self->tbl[idx];
    self->tbl[idx] = node;
}
