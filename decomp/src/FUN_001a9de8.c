#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pool1a9de8 {
    void *unk0;
    void *unk4;
    char pad8[0x500];
    s8 unk508;
    char pad509[3];
} Pool1a9de8;

typedef struct Rec1a9de8 {
    s16 unk0;
    char pad2[0x80];
} Rec1a9de8;

typedef struct Obj1a9de8 {
    void *vtable;
    char unk4[0x3C];
    char unk40[0x3C];
    char unk7C[0x3C];
    char unkB8[0x48];
    Pool1a9de8 unk100;
    char pad60C[0x900];
    s32 unkF0C;
    char padF10[4];
    Rec1a9de8 unkF14[4];
} Obj1a9de8;

extern char D_003B73C8[];
extern char D_003D46E8[];
extern char D_003D4700[];
extern char D_003D4718[];
extern char D_003D4730[];
extern char D_003F8088[];

extern void *StringManager_construct(Obj1a9de8 *);
extern void *HashTable_AnsiHashKey_SharedString_construct(void *, s32, const char *);
extern void *HashTable_UnicodeHashKey_SharedString_construct(void *, s32, const char *);
extern void *HashTable_LongHashKey_SharedString_construct(void *, s32, const char *);
extern void MemPool_construct(void *, const char *, s32, s32, s32);

static inline void pool_init(Pool1a9de8 *p) {
    p->unk0 = D_003F8088;
    p->unk4 = D_003F8088;
    p->unk508 = 0;
}

Obj1a9de8 *StringManagerImpl_construct(Obj1a9de8 *self) {
    s32 i;

    StringManager_construct(self);
    self->vtable = D_003B73C8;
    HashTable_AnsiHashKey_SharedString_construct(self->unk4, 0xAF0, D_003D46E8);
    HashTable_UnicodeHashKey_SharedString_construct(self->unk40, 0x2EE, D_003D4700);
    HashTable_LongHashKey_SharedString_construct(self->unk7C, 0x6E, D_003D4718);
    MemPool_construct(self->unkB8, D_003D4730, 8, 100, 1);
    pool_init(&self->unk100);
    self->unkF0C = 1;
    for (i = 0; i < 4; i++) {
        self->unkF14[i].unk0 = 0;
    }
    self->unk100.unk0 = 0;
    return self;
}
