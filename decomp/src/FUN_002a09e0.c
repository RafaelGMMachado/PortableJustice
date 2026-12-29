/* FUN_002a09e0: cria um projetil/filhote na posicao do gerador e o insere nas listas.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Child {
    char p0[0x40];
    u64 lo : 50;
    u64 id : 6;             /* bits 50..55 */
} Child;

typedef struct Sink {
    char p0[0x10];
    struct VE *vt;          /* 0x10 */
} Sink;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    char p4[8];
    Sink *sink;             /* 0x0C */
} Node;

typedef struct List {
    s32 x0;
    Node *head;             /* 0x04 */
} List;

typedef struct Obj {
    struct VE *vt;          /* 0x00 */
    char p4[0x3C];
    u64 lo : 50;            /* 0x40 */
    u64 id : 6;
    char p48[0x14];
    u16 count;              /* 0x5C */
    u16 mode;               /* 0x5E */
    union {
        struct {
            u64 wave : 3;
        } b;
        struct {
            u32 wv : 3;
            f32 radius;
        } r;
    } u60;
    List list;              /* 0x68 */
    char p70[4];
    char *type;             /* 0x74 */
} Obj;

typedef V3 *(*PosFn)(void *);
typedef f32 (*FloatFn)(void *);
typedef void (*VoidFn)(void *);

extern V3 FUN_00182c38(BYREF(V3) c, s32 dist, s32 r, s8 *ok, s32 force);
extern u32 FUN_00188c60(void *o);
extern Child *FUN_001846f0(char *type, V3 *pos, s16 seed, s32 a3);
extern void FUN_00174bc8(void *list, void *link, void *obj);
extern void FUN_001a5e98(void);
extern s64 actor_get_flags(Child *o);
extern void FUN_00188fd0(Child *o, s64 flags);

static inline f32 range_of(Obj *o) {
    struct VE *e = &o->vt[5];
    return ((FloatFn)e->f)((char *)o + e->d);
}

static inline void set_id(Child *c, u8 id) {
    c->id = id;
}

s32 FUN_002a09e0(Obj *self) {
    V3 pos;
    s8 ok[16];
    Child *c;
    Node *n;
    struct VE *e = &self->vt[1];

    pos = *((PosFn)e->f)((char *)self + e->d);
    if (range_of(self) > 0.0f) {
        {
            V3 tmp;
            tmp = FUN_00182c38(BYREF_ARG(pos), (s32)range_of(self), (s32)self->u60.r.radius, ok, 0);
            pos = tmp;
        }
        if (!ok[0])
            return 0;
    }
    c = FUN_001846f0(self->type, &pos, FUN_00188c60(self), 0);
    FUN_00174bc8(&self->list, (char *)c + 0x20, c);
    set_id(c, self->id);
    FUN_001a5e98();
    self->u60.b.wave = self->u60.r.wv + 1;
    self->count++;
    if (!(self->mode >= 1 && self->mode <= 9)) {
        if (self->count >= 4)
            FUN_00188fd0(c, actor_get_flags(c) | ((s64)0x8000 << 27));
        if (self->count >= 14)
            FUN_00188fd0(c, actor_get_flags(c) | ((s64)0x8000 << 28));
    }
    for (n = self->list.head; n != 0; n = n->next) {
        Sink *s = n->sink;
        struct VE *v;

        FUN_00174bc8(s, (char *)c + 0x20, c);
        v = &s->vt[2];
        ((VoidFn)v->f)((char *)s + v->d);
    }
    return 1;
}
