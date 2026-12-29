/* Troca o alvo guardado quando o novo candidato esta mais perto do que o atual. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y; } V2;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct { u8 pad0[0xC]; Obj *obj; } Ref;
typedef struct { Ref *ref; } Handle;
typedef struct {
    u8 pad0[4];
    Handle cur;
    u8 pad8[0x10];
    u8 state;
} Self;

extern Obj *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern void handle_set(Handle *, void *);

typedef V2 *(*PosFn)(void *);
#define POS(o) (((PosFn)(o)->vt[1].fn)((char *)(o) + (o)->vt[1].delta))

static inline s32 has(Obj *o)
{
    s32 x = 0;

    if (o)
        x = 1;
    return x;
}

static inline s32 valid(Handle *h)
{
    if (h->ref == 0)
        return 0;
    return has(h->ref->obj);
}

static inline s32 differs(Handle *h, Obj *o)
{
    s32 r = 0;

    if (h->ref == 0) {
        if (o)
            goto set;
    } else if (h->ref->obj != o) {
    set:
        r = 1;
    }
    return r;
}

static inline f32 dist2(V2 *a, V2 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return dx * dx + dy * dy;
}

void StandardTarget_v3(Self *self, Handle *h)
{
    if (self->state == 1) {
        Obj *a = handle_target(&h[0]);
        Obj *b = handle_target(&h[1]);
        /* Dois asm vazios: alongam a vida dos valores e acertam a alocacao dos registradores salvos. */
        __asm__("");
        __asm__("");

        if (valid(&self->cur) && differs(&self->cur, b)) {
            s64 mask = (actor_get_flags(a) & ((s64)0xF000 << 21)) | ((s64)0xC810 << 19);

            if (!(actor_get_flags(b) & mask)) {
                V2 *pa = POS(a);
                V2 *pb = POS(b);
                f32 d = dist2(pa, pb);
                V2 *pc = POS(a);
                Obj *c = handle_target(&self->cur);

                if (d < dist2(pc, POS(c)))
                    handle_set(&self->cur, b);
            }
        }
    }
}
