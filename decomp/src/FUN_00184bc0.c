#include "../include/common.h"

/* Grava um objeto no bloco de fase (o inverso da leitura de FUN_00184930). Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;

typedef struct Ent {
    s32 name;               /* 0x00 */
    s16 size;               /* 0x04 */
    s16 kind;               /* 0x06 */
    V3 pos;                 /* 0x08 */
    s32 args[1];            /* 0x14, termina em zero */
} Ent;

typedef struct Obj Obj;
typedef struct TypeInfo { char *name; } TypeInfo;

typedef struct Vt {
    s32 d0;
    TypeInfo *(*type)(void);                            /* 0x04 */
    struct { s16 d, i; V3 *(*f)(void *); } pos;         /* 0x08 */
    char p10[0xD0];
    struct { s16 d, i; s32 (*f)(void *, void *); } save;  /* 0xE0 */
} Vt;

struct Obj {
    Vt *vt;                 /* 0x00 */
    u16 kind;               /* 0x04 */
    char p6[0x26];
    char *name;             /* 0x2C */
    char **args;            /* 0x30 */
};

extern s32 FUN_00184ad0(char *);

static inline V3 *get_pos(Obj *o)
{
    return o->vt->pos.f((char *)o + o->vt->pos.d);
}

static inline s32 save_data(Obj *o, void *data)
{
    return o->vt->save.f((char *)o + o->vt->save.d, data);
}

s32 FUN_00184bc0(Obj *self, char *out)
{
    char buf[512];
    char *start = out;
    Ent *e = (Ent *)out;
    char *s = self->name;
    s32 n;

    if (s == 0) {
        s = self->vt->type()->name;
        goto test;
        do {
            s++;
test:       ;
        } while (*s >= '0' && *s <= '9');
    } else {
        s32 i = 0;

        while (*s != 0 && *s != ';' && *s != ',') {
            u8 ch = *s++;

            buf[i++] = ch;
        }
        buf[i] = 0;
        s = buf;
        /* alongam a vida de self no alocador (s1/s2) */
        asm("");
        asm("");
        asm("");
    }
    
    e->name = FUN_00184ad0(s);
    e->kind = self->kind;
    e->pos.x = get_pos(self)->x; e->pos.y = get_pos(self)->y; e->pos.z = get_pos(self)->z;
    n = 0;
    
    if (self->args != 0) {
        for (; self->args[n] != 0; n++)
            e->args[n] = FUN_00184ad0(self->args[n]);
    }
    e->args[n] = 0;
    out += n * 4 + 0x18;
    out = (char *)(((__PTRDIFF_TYPE__)out + 7) & -8);
    out += save_data(self, out);
    out = (char *)(((__PTRDIFF_TYPE__)out + 3) & -4);
    e->size = out - start;
    return out - start;
}
