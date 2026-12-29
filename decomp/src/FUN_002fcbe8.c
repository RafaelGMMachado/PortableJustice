#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    void *p0;
    void *p1;
    void *p2;
} List;

typedef struct {
    char pad000[4];
    /* 0x04 */ void *vtbl;
    /* 0x08 */ s32 f08;
    /* 0x0C */ s32 f0C;
    /* 0x10 */ s32 f10;
    /* 0x14 */ s32 f14;
    /* 0x18 */ s32 f18;
    /* 0x1C */ s32 f1C;
    /* 0x20 */ void *f20;
    /* 0x24 */ void *f24;
    /* 0x28 */ List lists[3];
    /* 0x4C */ List list;
    /* 0x58 */ char table[48];
    /* 0x88 */ s32 f88;
} Obj;

extern char D_003C5570[];
extern char D_003E9470[];
extern char D_003E9480[];
extern char D_003F9CA8[];

extern void TheKeyState_construct(Obj *);
extern void *lib_memset(void *, s32, s32);
extern void *lump_get_entry(char *, char *, s32);

static inline void list_init(List *l)
{
    l->p0 = 0;
    l->p1 = 0;
    l->p2 = 0;
}

Obj *TheKeyStateMakePortal_construct(Obj *self)
{
    List *p;
    s32 n;

    TheKeyState_construct(self);
    self->f08 = 0;
    self->vtbl = D_003C5570;
    self->f0C = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->f18 = 0;
    self->f1C = 0;
    self->f20 = 0;
    self->f24 = 0;
    p = self->lists;
    n = 2;
    do {
        list_init(p);
        p++;
        n--;
    } while (n != -1);
    list_init(&self->list);
    lib_memset(self->table, 0, sizeof(self->table));
    self->f88 = 0;
    self->f20 = lump_get_entry(D_003F9CA8, D_003E9470, 1);
    self->f24 = lump_get_entry(D_003F9CA8, D_003E9480, 1);
    return self;
}
