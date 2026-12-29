/* FUN_0012f968: atualização de um efeito preso a um ator (hipótese). Apaga o próprio objeto
   quando o ator sai do estado 15; senão conta o tempo e dispara FUN_00130458 no quadro 17. */
#include "../include/function_names.h"
typedef short s16;
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

typedef struct {
    s16 delta;
    s16 index;
    void *pfn;
} VEntry;

typedef struct {
    char pad0[0xA8];
    VEntry destroy; /* 0xA8 */
} ObjVtbl;

typedef struct {
    char pad0[0xAC];
    u8 fAC;
    char pad1[0x784 - 0xAD];
    s32 state;  /* 0x784 */
    s32 f788;
    s32 next;   /* 0x78C */
} Actor;

typedef struct {
    u32 active : 1;
    u32 phase : 2;
    u32 hits : 2;
} Flags;

typedef struct Self {
    s32 f0;
    s32 handle;    /* 0x04 */
    ObjVtbl *vtbl; /* 0x08 */
    Flags flags;   /* 0x0C */
    s32 timer;     /* 0x10 */
    s32 value;     /* 0x14 */
} Self;

typedef void (*DtorFn)(void *, s32);

extern Actor *handle_target(void *);
extern void FUN_00130458(Self *, s32);

/* estado 15 do ator, com o próximo estado vazio (-1) ou também 15 */
static inline s32 notState(Actor *a, s32 st) { return a->state != st; }
static inline s32 isNone(s32 n) { return n == -1; }

s32 EffectWWomanBlock_v2(Self *self) {
    Actor *a = handle_target(&self->handle);
    s32 done = 0;

    if (!self->flags.active || notState(a, 15) || (!isNone(a->next) && (a->next ^ 15) != 0)) {
        done = 1;
    }
    if (done) {
        if (self) {
            VEntry *d = &self->vtbl->destroy;
            ((DtorFn)d->pfn)((char *)self + d->delta, 3);
        }
        return 0;
    }
    if (self->timer == 0) {
        a->fAC = self->value;
        self->timer = -1;
        self->flags.phase = 0;
        return 1;
    } else if (self->timer > 0) {
        if (self->timer == 17) {
            if (self->flags.hits & 1) {
                FUN_00130458(self, 1);
            }
            if (self->flags.hits & 2) {
                FUN_00130458(self, 2);
            }
            self->flags.hits = 0;
        }
        self->timer--;
    }
    return 1;
}
