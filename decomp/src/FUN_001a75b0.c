#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Info {
    char pad0[0xC];
    s32 count;
    char pad10[0xC];
    s32 size;
} Info;

typedef struct Pool {
    char pad0[0x28];
    Info *info;
    char pad2C[0x10];
} Pool;

typedef struct Self {
    s32 x0;
    Pool a;
    Pool b;
    Pool c;
    Info d;
} Self;

typedef struct Total {
    s32 size;
    s32 bytes;
} Total;

extern char D_003D3A98[];
extern char D_003D3AA8[];
extern char D_003F8090[];
void FUN_0017c6b8(char *a0, ...);
void debug_print(s32 level, char *fmt, ...);
f64 lib_fptodp(f32 x);

static inline s32 infoTotal(Info *i) { return i->size * i->count; }
static inline s32 poolSize(Pool *p) { return p->info->size; }
static inline s32 poolTotal(Pool *p) { return p->info->size * p->info->count; }
static inline s32 poolBytes(Pool *p) { return p->info->count * p->info->size; }

void StringManagerImpl_v16(Self *self, Total *total, Info **out, char *name)
{
    Pool *a;
    Pool *b;
    Pool *c;

    FUN_0017c6b8(D_003D3A98, total);
    a = &self->a;
    b = &self->b;
    c = &self->c;
    total->size += a->info->size;
    total->bytes += a->info->count * a->info->size;
    total->size += b->info->size;
    total->bytes += b->info->count * b->info->size;
    total->size += b->info->size;
    total->bytes += c->info->count * c->info->size;
    if (name != 0) {
        Info *d = &self->d;
        s32 h = d->size;
        u32 n = d->count * h;
        debug_print(0x20, D_003D3AA8, name != 0 ? name : D_003F8090, h, lib_fptodp((f32)n * (1.0f / 1024.0f)),
                     poolSize(a), poolTotal(a), poolSize(b), poolTotal(b), poolSize(c), poolTotal(c));
    }
    *out = &self->d;
}
