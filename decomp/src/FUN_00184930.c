#include "../include/common.h"

/* Percorre os objetos gravados num bloco de fase e cria cada um. Nomes sao hipoteses. */
asm(".extern D_003FAF6C, 4");

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Ent {
    s32 name;               /* 0x00 */
    s16 size;               /* 0x04 */
    s16 kind;               /* 0x06 */
    V3 pos;                 /* 0x08 */
    s32 args[1];            /* 0x14, termina em zero */
} Ent;

typedef struct Block {
    s16 count;
    u16 flags;
    s32 strings;
} Block;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void (*f)(void *, void *);
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

extern s32 (*D_003FAF6C)(s32);
extern char *D_003FAF84;

extern s32 FUN_00184ba8(s32);
extern Obj *FUN_001846f0(s32, V3 *, s32, s32 *);
extern void FUN_00182188(void);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void *align8(void *p)
{
    return (void *)(((__PTRDIFF_TYPE__)p + 7) & -8);
}

static inline void read_data(Obj *o, void *data)
{
    VEntry *e = &o->vt[27];

    e->f((char *)o + e->d, data);
}

s32 FUN_00184930(Block *b, s32 filter)
{
    Ent *next = (Ent *)(b + 1);
    s32 n = b->count;
    s32 load = b->flags & 1;
    s32 done = b->flags & 2;
    V3 pos;
    s32 i;

    b->flags |= 2;
    D_003FAF84 = (char *)(b->strings + (__PTRDIFF_TYPE__)b);
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    for (i = 0; i < n; i++) {
        Ent *e = next;
        s32 type;

        next = (Ent *)((char *)next + next->size);
        type = FUN_00184ba8(e->name);
        if (filter == 0 || (D_003FAF6C != 0 && D_003FAF6C(type) != 0)) {
            s32 *args = e->args;
            s32 k;
            Obj *o;

            v3_set(&pos, e->pos.x, e->pos.y, e->pos.z);
            for (k = 0; args[k] != 0; k++) {
                if (!done)
                    args[k] = FUN_00184ba8(args[k]);
            }
            o = FUN_001846f0(type, &pos, e->kind, args);
            if (load && o != 0)
                read_data(o, align8(&e->args[k + 1]));
        }
    }
    FUN_00182188();
    return (char *)next - (char *)b;
}
