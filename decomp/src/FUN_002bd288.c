/* FUN_002bd288: passo de um controlador de estados que chama o script do estado atual (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Script Script;
struct Script {
    s32 f0;
    s32 f4;
    char *vt;                                   /* 0x08 */
    s32 (*fn)(void *, u16, u16);                /* 0x0C */
    u16 f10;
    u16 frame;                                  /* 0x12 */
};

typedef struct { void *owner; char pad4[0x18 - 4]; s32 flags; } Ctx;

typedef struct {
    s32 f0;
    char sub[0x2C - 4];
    Script cur;                                 /* 0x2C */
    Script next;                                /* 0x40 */
    s32 wait;                                   /* 0x54 */
    char pad58[2];
    u16 ev;                                     /* 0x5A */
    u16 ev2;                                    /* 0x5C */
} Self;

extern char D_003B57D8[];
extern void ScriptFunction_construct_0019d000(Script *);
extern void ScriptFunction_destroy(Script *, s32);
extern void FUN_0019d0c0(Script *, Script *);
extern void FUN_0019d108(Script *, s32);
extern s32 FUN_0019d150(Script *);
extern s32 FUN_00253da0(void *);
extern s32 FUN_002542d8(void *, void *);
extern void StandardTarget_v2(void *, Ctx *, s32);
extern s32 StandardTarget_v4(void *);

static inline s32 empty(Script *s) { return s->f4 == 0x7FFFFFFF && s->fn == 0; }
static inline void assign(Script *d, Script *s)
{
    FUN_0019d0c0(d, s);
    d->fn = s->fn;
    d->frame = 0;
}
static inline void init(Script *s)
{
    ScriptFunction_construct_0019d000(s);
    s->vt = D_003B57D8;
    s->fn = 0;
    s->frame = 0;
}
static inline void fini(Script *s)
{
    s->vt = D_003B57D8;
    ScriptFunction_destroy(s, 2);
}
static inline void clear(Script *d)
{
    Script tmp;

    init(&tmp);
    assign(d, &tmp);
    fini(&tmp);
}
static inline s32 call(Script *s, void *owner, u16 frame, u16 ev)
{
    if (s->fn)
        return s->fn(owner, frame, ev);
    FUN_0019d108(s, FUN_00253da0(owner));
    FUN_0019d108(s, frame);
    FUN_0019d108(s, ev);
    return FUN_0019d150(s);
}

void StandardBehaviorThread_v2(Self *self, Ctx *ctx, s32 run)
{
    u16 frame;
    s32 r;
    Script *cur;

    if (!empty(&self->next)) {
        assign(&self->cur, &self->next);
        clear(&self->next);
        self->wait = 1;
        self->ev = 0;
    }
    cur = &self->cur;
    if (empty(cur))
        return;

    if (self->wait >= 2) {
        self->wait--;
    } else if (self->wait == 1) {
        self->wait = 0;
        self->ev |= 1;
    }
    frame = cur->frame;
    if (frame) {
        frame++;
        cur->frame = frame;
    }
    if (ctx->flags & 1)
        self->ev = (self->ev & ~4) | 2;
    else if (ctx->flags & 2)
        self->ev = (self->ev & ~2) | 4;

    StandardTarget_v2(self->sub, ctx, run);
    if (!run)
        return;

    if (StandardTarget_v4(self->sub) && !(self->ev & 0x10))
        self->ev = (self->ev | 0x30) & ~0x40;
    else if (!StandardTarget_v4(self->sub) && (self->ev & 0x10))
        self->ev = (self->ev | 0x40) & ~0x30;

    if (FUN_002542d8(ctx->owner, self->sub)) {
        self->ev |= 0x100;
        self->ev2 |= 0x100;
    } else {
        self->ev &= ~0x100;
        self->ev2 &= ~0x100;
    }

    if (self->ev & 0x1E7) {
        r = call(cur, ctx->owner, frame, self->ev);
        if (r)
            self->wait = r;
        self->ev &= 0xFE18;
        if (self->wait == -1)
            clear(cur);
        if (!frame)
            self->cur.frame = 1;
    }
}
