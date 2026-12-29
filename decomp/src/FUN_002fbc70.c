/* FUN_002fbc70: conta o intervalo, encurta o proximo quando zera, avisa os alvos e segue o
 * modo do objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

/* campos de int num bloco alinhado em 8: o compilador acessa 64 bits de uma vez */
typedef struct Flags {
    u32 mode : 2;
    u32 other : 16;
    u32 blink : 1;      /* bit 18 */
    u32 count : 5;      /* bit 19 */
    u32 period : 5;     /* bit 24 */
} __attribute__((aligned(8))) Flags;

typedef struct Self {
    VEnt *vt;
    char pad4[0x28C];
    union {
        Flags f;
        u64 flags;      /* bits 0-1 modo, 18 pisca, 19-23 contador, 24-28 periodo */
    } u;                /* 0x290 */
} Self;

typedef struct Msg {
    Self *owner;
    f32 scale;
    V3 v;
    s16 kind;           /* 0x14 */
    s32 flags;          /* 0x18 */
} Msg;

extern s32 lib_fixunssfsi(f32);
extern void FUN_002fc190(Self *self);
extern void FUN_002fc388(Self *self);
extern void FUN_002fc3e8(Self *self);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void vcall2(void *o, s32 i, void *a) {
    VEnt *e = &((Obj *)o)->vt[i];
    ((void (*)(void *, void *))e->fn)((char *)o + e->delta, a);
}

static inline void vcallf(void *o, s32 i, void *a, f32 f) {
    VEnt *e = &((Obj *)o)->vt[i];
    ((void (*)(void *, void *, f32))e->fn)((char *)o + e->delta, a, f);
}

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void msg_init(Msg *m, Self *self) {
    m->owner = self;
    m->scale = 1.0f;
    v3set(&m->v, 0.0f, 0.0f, 0.0f);
    m->kind = 0;
    m->flags = 0;
}

void boss_TheKeyGrenade_v23(Self *self) {
    Msg m;

    if (--self->u.f.count == 0) {
        u32 next = (self->u.flags & 0x1F000000) ? (u32)(self->u.flags >> 24) & 0x1F : 1;
        u32 n;
        u64 v;

        self->u.flags = (self->u.flags & ~(u64)(0x1F << 19)) | ((u64)next << 19);
        n = lib_fixunssfsi((f32)((u32)(self->u.flags >> 24) & 0x1F) * 0.86f);
        v = (self->u.flags & ~(u64)0x1F000000) | ((u64)(n & 0x1F) << 24);
        self->u.flags = (v & ~(u64)0x40000) | ((u64)(((u32)(v >> 18) ^ 1) & 1) << 18);
    }
    msg_init(&m, self);
    vcall2(vcall(self, 42), 8, &m);
    vcallf(vcall(vcall(self, 36), 8), 2, &m, 1.0f);
    switch ((u32)self->u.f.mode) {
    case 0:
        FUN_002fc190(self);
        break;
    case 1:
        FUN_002fc388(self);
        break;
    case 2:
        FUN_002fc3e8(self);
        break;
    }
}
