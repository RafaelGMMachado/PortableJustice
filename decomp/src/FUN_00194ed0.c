/* FUN_00194ed0: atende um pedido da fila e libera itens terminados dentro do tempo do quadro.
 * Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Ref { void *p; } Ref;

typedef struct Cmd {
    Ref a;              /* 0x00 */
    char f4[0xC];       /* 0x04 */
    Ref b;              /* 0x10 */
    u16 id;             /* 0x14 */
    u8 flags;           /* 0x16 */
    u8 mode;            /* 0x17 */
} Cmd;

typedef struct Item {
    u8 done;            /* 0x00 */
    char p1[3];
    Ref target;         /* 0x04 */
    char p8[8];
    s32 f10;            /* 0x10 */
    char p14[8];
    char f1C[0xC0];     /* 0x1C */
} Item;

typedef struct Self {
    Item *items;        /* 0x00 */
    void *queue;        /* 0x04 */
    s32 count;          /* 0x08 */
    s32 next;           /* 0x0C */
} Self;

typedef struct Tmp { s32 w[8]; } Tmp;

typedef Obj *(*ObjFn)(void *);
typedef void (*SetFn)(void *, void *, s32);

extern f32 FUN_0031c6e8(void);
extern Cmd *FUN_001961b0(void *);
extern void *handle_target(void *);
extern s32 FUN_00194b60(Self *, void *, void *, u16, u8);
extern s32 FUN_00194848(Self *, void *, void *, u16, u8);
extern void FUN_001964b0(Tmp *, void *);
extern void FUN_003889f8(Tmp *, s32);
extern s32 FUN_001b3530(void);
extern u32 FUN_00193ab0(Item *);
extern void handle_set(Ref *, void *);

#define CALL(t, o, n) ((t)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d)

static inline Obj *slot36(Obj *o)
{
    return CALL(ObjFn, o, 36);
}

static inline Obj *slot12(Obj *o)
{
    return CALL(ObjFn, o, 12);
}

static inline void slot6(Obj *o, void *a, s32 b)
{
    ((SetFn)o->vt[6].f)((char *)o + o->vt[6].d, a, b);
}

static inline void pop(Self *self)
{
    Tmp t;

    FUN_001964b0(&t, self->queue);
    FUN_003889f8(&t, 2);
}

static inline void release(Self *self, Item *it)
{
    handle_set(&it->target, 0);
    self->count--;
}

void FUN_00194ed0(Self *self)
{
    f32 limit = 16.666666f;
    f32 now = FUN_0031c6e8();
    Cmd *c;

    limit = ((s32)(now / limit) + 1) * limit - 3.0f;
    c = FUN_001961b0(self->queue);

    if (c && self->count < 15) {
        Ref *h = &c->b;

        if (h->p) {
            if (c->a.p) {
                void *a = handle_target(&c->a);

                if (FUN_00194b60(self, a, handle_target(h), c->id, c->flags))
                    pop(self);
            } else {
                pop(self);
            }
        } else if (c->mode) {
            if (FUN_00194848(self, handle_target(&c->a), c->f4, c->id, c->flags))
                pop(self);
        } else {
            pop(self);
        }
    }
    if (FUN_001b3530())
        return;
    do {
        Item *it;
        Ref *h;

        if (!self->count)
            break;
        it = &self->items[self->next];
        h = &it->target;
        if (h->p) {
            Obj *o = handle_target(h);
            u32 state = FUN_00193ab0(it);

            if (state < 2) {
if (state == 1) { do { slot6(slot12(slot36(o)), it->f1C, it->f10); } while (0); } else if (state == 0) { slot6(slot12(slot36(o)), 0, 0); }
                release(self, it);
            }
        } else if (it->done == 1) {
            release(self, it);
            it->done = 0;
        }
        if (++self->next == 15)
            self->next = 0;
    } while (!(limit < FUN_0031c6e8()));
}
