/* FUN_002fa718: atualizacao de um ataque/estado com contagem regressiva (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef void (*UpdFn)(void *, void *);

typedef struct Node { s32 pad[3]; void *obj; } Node;
typedef struct Handle { Node *p; } Handle;

typedef struct Frame {
    s32 f0;
    Handle h;                   /* 0x04 */
    f32 dt;                     /* 0x08 */
    s32 fC;
    s32 anim;                   /* 0x10 */
} Frame;

typedef struct Sub {
    char pad0[0x18];
    f32 total;                  /* 0x18 */
    f32 left;                   /* 0x1C */
} Sub;

typedef struct Fx {
    char pad0[0x88];
    s32 on;                     /* 0x88 */
} Fx;

typedef struct Self {
    VEnt *vt;
    char pad4[0x54];
    s8 st[2];                   /* 0x58 */
    char pad5A[6];
    char snd[0x54];             /* 0x60 */
    Fx fx;                      /* 0xB4 */
    char pad140[0x27C - 0x140];
    s32 f27c;                   /* 0x27C */
    char pad280[0x498 - 0x280];
    Sub sub;                    /* 0x498 */
    char pad4B8[0x4E0 - 0x4B8];
    s32 count;                  /* 0x4E0 */
    char pad4E4[0x20];
    Handle target;              /* 0x504 */
    Handle first;               /* 0x508 */
    Handle second;              /* 0x50C */
} Self;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern f32 FUN_00188c88(void *);
extern void *FUN_002fab70(Self *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_002fcb20(void *);
extern void FUN_002fcb30(void *, const char *);
extern void FUN_002fccc8(Fx *, s32);
extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern void FUN_00182110(void *);
extern char D_003E90C8[];

static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return e->f((char *)o + e->d);
}

static inline s32 valid(Handle *h) { return h->p != 0; }

static inline s32 differs(Handle *a, Handle *b)
{
    s32 r = 0;
    if ((valid(a) && !valid(b)) || (!valid(a) && valid(b)) || (valid(a) && valid(b) && a->p->obj != b->p->obj))
        r = 1;
    return r;
}

static inline void drop(Handle *a, Handle *b)
{
    if (a->p != 0) {
        if (differs(a, b))
            FUN_00182110(handle_target(a));
    }
}

void boss_TheKey_v30(Self *self, Frame *frame)
{
    if ((actor_get_flags(self) & 0x800000) == 0 && self->f27c == 0) {
        s8 *st = self->st;
        void *o = vcall(self, 42);
        VEnt *e = &((Obj *)o)->vt[9];
        Sub *sub;
        f32 was;
        f32 now;

        ((UpdFn)e->f)((char *)o + e->d, frame);
        FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
        if ((self->st[0] == 3 || self->st[0] == 0) && st[1] == -1) {
            void *res = FUN_002fab70(self, frame->anim);

            FUN_00106938(vcall(vcall(vcall(self, 36), 8), 11), res, 0x800, 0.1f, 0.1f);
        }
        sub = &self->sub;
        {
            f32 left = sub->left;
            f32 total = sub->total;
            f32 next = left - frame->dt;

            was = left / total;
            now = next / total;
            sub->left = next;
        }
        if (FUN_00188c88(self) < 0.3f) {
            if (FUN_002fcb20(self->snd))
                FUN_002fcb30(self->snd, D_003E90C8);
        }
        {
            f32 limit = (f32)(2 - self->count) * 0.33f;

            if (limit <= was && now < limit) {
                Fx *fx = &self->fx;

                FUN_002fccc8(fx, 0);
                fx->on = 1;
                st[1] = 2;
                sub->left = sub->total * (f32)(2 - self->count) * 0.33f - 5.0f;
                self->count++;
            }
        }
        {
            Handle *fh = &frame->h;

            if (frame->h.p != 0) {
                if (FUN_00188c88(self) < 0.2f)
                    handle_set(&self->target, handle_target(fh));
            }
        }
        if (self->sub.left < 0.0f) {
            self->st[1] = 1;
            {
                Handle *h = &self->first;

                if (self->first.p != 0)
                    FUN_00182110(handle_target(h));
                drop(&self->second, h);
            }
            FUN_00188fd0(self, actor_get_flags(self) | 0x800200);
        }
    }
}
