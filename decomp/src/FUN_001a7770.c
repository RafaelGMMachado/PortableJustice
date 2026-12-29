#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry {
    s16 delta;
    s16 pad;
    void (*fn)(void *self);
} VEntry;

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
    VEntry *vtbl;
    Pool a;
    Pool b;
    Pool c;
    Info d;
} Self;

typedef struct Total {
    s32 size;
    s32 bytes;
} Total;

static inline s32 poolSize(Pool *p) { return p->info->size; }
static inline s32 poolTotal(Pool *p) { return p->info->size * p->info->count; }

extern char D_003D3B18[];
extern char D_003F8098[];
extern char D_003D3B50[];
extern char D_003D3BC8[];
extern char D_003D3C20[];
extern char D_003D3C78[];
extern char D_003D3CB0[];
void debug_print(s32 level, char *fmt, ...);
f64 lib_fptodp(f32 x);
void FUN_0017b350(char *name);
void FUN_0038b0f0(Pool *p);
void FUN_0038b150(Pool *p);
void FUN_0038b1b0(Pool *p);
void FUN_0017d000(Info *p);
void FUN_001a9f90(void);
void FUN_001aa018(void);
void FUN_0038b218(Pool *p, void (*cb)(void));
void FUN_0038b2b0(Pool *p, void (*cb)(void));

void StringManagerImpl_v17(Self *self, s32 full)
{
    Info *d = &self->d;
    Pool *a = &self->a;
    Pool *b = &self->b;
    Pool *c = &self->c;
    s32 h;
    u32 n;

    debug_print(0x20, D_003D3B18);
    FUN_0017b350(D_003F8098);
    FUN_0038b0f0(a);
    FUN_0038b150(b);
    FUN_0038b1b0(c);
    FUN_0017d000(d);
    h = d->size;
    n = d->count * h;
    debug_print(0x20, D_003D3B50, h, lib_fptodp((f32)n * (1.0f / 1024.0f)),
                 poolSize(a), poolTotal(a), poolSize(b), poolTotal(b), poolSize(c), poolTotal(c));
    if (full) {
        debug_print(0x20, D_003D3BC8);
        FUN_0038b218(a, FUN_001a9f90);
        debug_print(0x20, D_003D3C20);
        FUN_0038b2b0(b, FUN_001aa018);
        debug_print(0x20, D_003D3C78);
        self->vtbl[18].fn((char *)self + self->vtbl[18].delta);
    }
    debug_print(0x20, D_003D3CB0);
}
