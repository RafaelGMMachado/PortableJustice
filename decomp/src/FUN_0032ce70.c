/* Lê do fluxo um grupo (id, posição, orientação) e acrescenta as suas entradas até o fim. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z, w; } Vec4;

typedef struct {
    char pad00[0x20];
} Xform;

typedef struct {
    char pad00[0x30];
    /* 0x30 */ Vec4 pos;
    /* 0x40 */ char xform[0x20];
} Group;

typedef struct {
    char pad000[0x10];
    /* 0x10 */ Group *group;
    char pad014[0x18];
    /* 0x2C */ u8 *data;
    /* 0x30 */ s64 pos;
    char pad038[0x38];
    /* 0x70 */ s64 end;
} Obj;

extern void FUN_0032aea8(Obj *self);
extern void *FUN_0017c778(s32 size);
extern Group *FText_construct(void *mem, s32 id);
extern void FUN_003282c8(Obj *self, Group *g);
extern void FUN_0032aa70(Obj *self, Vec4 *out);
extern void FUN_00329640(Xform *x);
extern void FUN_0032ab40(Obj *self, Xform *x);
extern void FUN_003297d0(char *dst, Xform *x);
extern void *FUN_0032cab0(Obj *self, u8 a, u8 b, s32 arg);
extern void FUN_0033d450(Group *g, void *entry);

static inline s32 rd16(Obj *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 2;
    return p[0] | (p[1] << 8);
}

static inline u8 rd8(Obj *o)
{
    return o->data[(s32)o->pos++];
}

void FUN_0032ce70(Obj *self, s32 arg)
{
    s32 id;
    Group *g;
    Vec4 v;
    Xform x;
    Xform *px;
    u8 a, b;
    void *e;

    FUN_0032aea8(self);
    id = rd16(self);
    g = FText_construct(FUN_0017c778(0x60), id);
    FUN_003282c8(self, g);
    self->group = g;
    FUN_0032aa70(self, &v);
    px = &x;
    asm("" : "=r"(px) : "0"(px));
    g->pos = v;
    FUN_00329640(px);
    FUN_0032ab40(self, px);
    FUN_003297d0(g->xform, px);
    FUN_0032aea8(self);
    a = rd8(self);
    FUN_0032aea8(self);
    b = rd8(self);
    do {
        e = FUN_0032cab0(self, a, b, arg);
        if (e)
            FUN_0033d450(g, e);
    } while ((u64)self->pos < (u64)self->end && e);
}
