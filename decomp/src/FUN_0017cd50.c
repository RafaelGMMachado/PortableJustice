#include "../include/common.h"

typedef struct Pool Pool;

typedef struct {
    s16 delta;
    s16 index;
    void *(*fn)(void *self, u32 size);
} VEntry;

typedef struct {
    void *next;
    char *data;
} Chunk;

struct Pool {
    Chunk *chunks;
    void *free;
    s32 count;
    s32 size;
    u32 align;
    s32 f14;
    s32 nchunks;
    s32 used;
    s32 peak;
    s32 pad24[8];
    VEntry *vt;
};

static inline const u32 *umax(const u32 *a, const u32 *b) {
    return *a < *b ? b : a;
}

static inline void chunk_init(Chunk *c, void *next, char *data) {
    c->next = next;
    c->data = data;
}

/* Cresce o pool: aloca um bloco e encadeia os elementos livres. */
void FUN_0017cd50(Pool *self) {
    Chunk c;
    u32 min = 8;
    void *next = self->chunks;
    u32 head = *umax(&self->align, &min);
    VEntry *e = &self->vt[2];
    char *mem = e->fn((char *)self + e->delta, head + self->count * self->size);
    char *p;
    s32 i;

    if (mem == 0)
        return;
    self->nchunks++;
    self->chunks = (Chunk *)mem;
    chunk_init(&c, next, mem + head);
    *(Chunk *)mem = c;
    p = self->chunks->data;
    *(void **)p = self->free;
    p += self->size;
    for (i = 1; i < self->count; i++) {
        *(void **)p = p - self->size;
        p += self->size;
    }
    self->free = p - self->size;
}
