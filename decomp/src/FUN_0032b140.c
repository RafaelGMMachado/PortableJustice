#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Reader {
    char pad00[8];
    /* 0x08 */ void *movie;
    char pad0C[0x20];
    /* 0x2C */ u8 *data;
    /* 0x30 */ s64 pos;
    char pad38[0x28];
    /* 0x60 */ s64 start;
    /* 0x68 */ s64 body;
    /* 0x70 */ s64 end;
    /* 0x78 */ s64 length;
    char pad80[0x430];
    /* 0x4B0 */ s32 soundFormat;
    /* 0x4B4 */ s32 soundRate;
    /* 0x4B8 */ s32 soundSize;
    /* 0x4BC */ s32 soundType;
    /* 0x4C0 */ s32 soundCount;
    /* 0x4C4 */ u8 *tables;
    /* 0x4C8 */ s32 tablesSize;
} Reader;

extern void FUN_0032aea8(Reader *self);

static inline s32 rd16(Reader *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 2;
    return p[0] | (p[1] << 8);
}

static inline u8 rd8(Reader *o)
{
    return o->data[(s32)o->pos++];
}

typedef struct { f32 m[6]; } Matrix;
typedef struct { f32 mul[4]; f32 add[4]; s32 flags; } Color;

typedef struct { char pad00[0x10]; /* 0x10 */ s32 clip; } Item;

typedef struct Action {
    /* 0x00 */ s32 type;
    /* 0x04 */ Item *item;
    /* 0x08 */ s16 id;
    char pad0A[0xE];
    /* 0x18 */ s32 flags;
    /* 0x1C */ Matrix matrix;
    /* 0x34 */ Color color;
    /* 0x58 */ s64 ratio;
    /* 0x60 */ s16 clipDepth;
    /* 0x64 */ char *name;
    /* 0x68 */ void *actions;
    /* 0x6C */ struct Action *next;
} Action;

extern void *FUN_0017c778(s32 size);
extern Action *FUN_00330e78(void *mem);
extern void FUN_003352e0(void *movie, Action *a);
extern Item *FUN_00328310(Reader *self, u16 id);
extern void FUN_00329640(Matrix *m);
extern void FUN_0032ab40(Reader *self, Matrix *m);
extern void FUN_003297d0(Matrix *d, Matrix *s);
extern void *FUN_00327c50(void *mem);
extern void FUN_0032acc8(Reader *self, Color *c, s32 alpha);
extern void FUN_00327dd0(Color *d, Color *s);
extern u32 lib_strlen(const char *s);
extern void FUN_003310f0(Action *a, const char *name);

/* PlaceObject2 do SWF. */
void FUN_0032b140(Reader *self)
{
    s32 flags, id;
    Action *a;
    Matrix m;
    Color c;

    a = FUN_00330e78(FUN_0017c778(sizeof(Action)));
    a->type = 1;
    FUN_0032aea8(self);
    flags = rd8(self);
    id = rd16(self);
    a->flags = flags;
    a->id = id;
    if (flags & 2)
        a->item = FUN_00328310(self, rd16(self));
    if (flags & 4) {
        FUN_00329640(&m);
        FUN_0032ab40(self, &m);
        FUN_003297d0(&a->matrix, &m);
    }
    if (flags & 8) {
        FUN_00327c50(&c);
        FUN_0032acc8(self, &c, 1);
        FUN_00327dd0(&a->color, &c);
    }
    if (flags & 0x10)
        a->ratio = rd16(self);
    if (flags & 0x40) {
        a->clipDepth = rd16(self);
        if (a->item)
            a->item->clip = 1;
    }
    if (flags & 0x20) {
        char *name;

        FUN_0032aea8(self);
        name = (char *)self->data + (s32)self->pos;
        self->pos += lib_strlen(name) + 1;
        FUN_003310f0(a, name);
    }
    FUN_003352e0(self->movie, a);
}
