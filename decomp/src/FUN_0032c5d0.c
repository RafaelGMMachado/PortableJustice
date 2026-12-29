/* Lê uma ação do SWF (DoAction) e devolve o registro criado. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s16 delta;
    s16 index;
    void (*fn)();
} VEnt;

typedef struct Shape {
    char pad00[0x2C];
    /* 0x2C */ VEnt *vtbl;
} Shape;

typedef struct Reader {
    char pad00[8];
    /* 0x08 */ void *movie;
    char pad0C[4];
    /* 0x10 */ Shape *shape;
    char pad14[0x18];
    /* 0x2C */ u8 *data;
    /* 0x30 */ s64 pos;
    char pad38[0x48];
    /* 0x80 */ s64 fillBits;
    /* 0x88 */ s64 lineBits;
} Reader;

/* Chamada virtual do g++ 2.95: this ajustado pelo delta da entrada. */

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

typedef struct {
    /* 0x00 */ s32 code;
    /* 0x04 */ s16 frame;
    char pad06[0x12];
    /* 0x18 */ s64 value;
    /* 0x20 */ u16 size;
    /* 0x22 */ s16 jump;
    /* 0x24 */ u8 flags;
    /* 0x25 */ u8 skip;
    char pad26[6];
    /* 0x2C */ s32 next;
} Action; /* 0x30 */

extern char D_003ECF00[];
extern char D_003FA140[];
extern char D_006D5650[];

extern void *FUN_0017c778(s32 size);
extern Action *FUN_00326948(void *mem);
extern void FUN_00326b70(Action *a, char *s);
extern void FUN_00326be8(Action *a, char *s);
extern void FUN_00326c60(Action *a, char *s);
extern void FUN_00326cd8(Action *a, char *s);
extern u32 lib_strlen(const char *s);
extern s32 lib_sprintf(char *, const char *, ...);
extern f64 lib_fptodp(f32 v);
extern void debug_print(s32, const char *, ...);

static inline char *rdstr(Reader *o)
{
    char *s = (char *)o->data + (s32)o->pos;

    o->pos += lib_strlen(s) + 1;
    return s;
}

static inline s32 rd32(Reader *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 4;
    return p[0] | ((u64)p[1] << 8) | ((u64)p[2] << 16) | ((u64)p[3] << 24);
}

static inline f32 rdf32(Reader *o)
{
    union { s32 i; f32 f; } u;

    u.i = rd32(o);
    return u.f;
}

Action *FUN_0032c5d0(Reader *self)
{
    Action *a;
    u32 len = 0;
    u16 size = 1;
    s32 code;
    s64 end;

    FUN_0032aea8(self);
    code = rd8(self);
    if (code == 0)
        return 0;
    a = FUN_00326948(FUN_0017c778(0x30));
    if (!a) {
        debug_print(0x40000, D_003ECF00);
        return 0;
    }
    a->code = code;
    a->next = 0;
    if (code & 0x80) {
        FUN_0032aea8(self);
        len = rd16(self);
        size = len + 3;
    }
    a->size = size;
    end = len + self->pos;
    switch (a->code) {
    case 0x81:
        FUN_0032aea8(self);
        a->frame = rd16(self);
        break;
    case 0x83: {
        char *url, *target;

        FUN_0032aea8(self);
        url = rdstr(self);
        FUN_0032aea8(self);
        target = rdstr(self);
        FUN_00326cd8(a, url);
        FUN_00326b70(a, target);
        break;
    }
    case 0x8A:
        FUN_0032aea8(self);
        a->frame = rd16(self);
        FUN_0032aea8(self);
        a->value = rd8(self);
        break;
    case 0x8B:
        FUN_0032aea8(self);
        FUN_00326b70(a, rdstr(self));
        break;
    case 0x8C:
        FUN_0032aea8(self);
        FUN_00326be8(a, rdstr(self));
        break;
    case 0x8D:
        FUN_0032aea8(self);
        a->value = rd8(self);
        break;
    case 0x96: {
        s32 type;

        FUN_0032aea8(self);
        type = rd8(self);
        if (type == 1) {
            FUN_0032aea8(self);
            lib_sprintf(D_006D5650, D_003FA140, lib_fptodp(rdf32(self)));
            FUN_00326c60(a, D_006D5650);
        } else if (type == 0) {
            FUN_00326c60(a, (char *)self->data + (s32)self->pos);
        } else {
            FUN_00326c60(a, 0);
        }
        break;
    }
    case 0x9A:
        FUN_0032aea8(self);
        a->skip = rd8(self);
        break;
    case 0x99:
    case 0x9D:
        FUN_0032aea8(self);
        a->jump = rd16(self);
        break;
    case 0x9F:
        FUN_0032aea8(self);
        a->flags = rd8(self);
        break;
    }
    self->pos = end;
    return a;
}
