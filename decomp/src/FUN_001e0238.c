typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Slot {
    s32 pad0[3];
    VEntry *vt;
} Slot;

typedef struct Ctx {
    char pad0[0x72C];
    void *slot[16];
    char pad1[0x784 - 0x72C - 16 * 4];
    s32 idx;
} Ctx;

typedef struct Self {
    char pad0[0x13C];
    Ctx *ctx;
    char pad1[0x1F0 - 0x140];
    s32 flag;
} Self;

typedef void (*Fn0)(void *);
typedef void (*Fn1)(void *, void *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

void FUN_001e0238(Self *self) {
    Slot *s;
    char *a;
    char *c;

    s = ((Slot *)self->ctx->slot[self->ctx->idx]);
    ((Fn0)VENT(s, 0x10)->f)((char *)s + VENT(s, 0x10)->d);
    a = (char *)self + 4;
    c = (char *)self + 0x4C;
    self->ctx->slot[0] = a;
    self->ctx->slot[1] = (char *)self + 0x24;
    self->ctx->slot[8] = a;
    do { self->ctx->slot[4] = c; } while (0);
    s = ((Slot *)self->ctx->slot[self->ctx->idx]);
    ((Fn1)VENT(s, 0x8)->f)((char *)s + VENT(s, 0x8)->d, c);
    self->flag = 1;
}
