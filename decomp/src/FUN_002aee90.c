#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef int s64 __attribute__((mode(DI)));
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[9]; } Mat;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Src {
    char *vt;
    u16 ang;        /* 0x4 */
    char pad6[0x52];
    V3 dir;         /* 0x58 */
    char pad64[0x44];
    u8 hA8;         /* 0xA8 */
    char padA9[7];
    f32 hB0;        /* 0xB0 */
    char padB4[0x14];
    s32 hC8;        /* 0xC8 */
    s32 hCC;        /* 0xCC */
} Src;

typedef struct Self {
    char *vt;       /* 0x0 */
    s16 ang;        /* 0x4 */
    char pad6[0x52];
    V3 vel;         /* 0x58 */
    u8 h64;         /* 0x64 */
    u8 h65;         /* 0x65 */
    u16 h66;        /* 0x66 */
    s16 h68;        /* 0x68 */
    s16 h6A;
    f32 h6C;        /* 0x6C */
    u64 h70;        /* 0x70 */
    s32 h78;        /* 0x78 */
    s32 h7C;        /* 0x7C */
    s32 h80;        /* 0x80 */
    s32 h84;        /* 0x84 */
    s32 h88;        /* 0x88 */
    s32 h8C;        /* 0x8C */
} Self;

/* 0x60 reutiliza o mesmo objeto: ver campo f60 */
typedef struct SrcF { char pad[0x60]; f32 f60; } SrcF;

extern char D_003E59B8[];
extern char D_003C11B8[];
extern char D_003A9F00[];
extern char D_003A9F10[];
extern char D_003A9F20[];
extern struct { u32 seed; } D_003F727C;
extern f32 sqrtf(f32);
extern void GameObject_construct_00188550(Self *, char *, V3 *, s32);
extern void *lib_memset(void *, s32, s32);
extern void GameObject_v6(Self *, f32);
extern u64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, u64);
extern void GameObject_v4(Self *, s32);
extern void FUN_00140f80(Mat *);
extern void FUN_001417d8(Mat *, s32, s32);
extern void FUN_001424a8(V3 *, Mat *, V3 *);
extern void FUN_00181ce8(Self *);
extern s32 lump_get_entry(char *, char *, s32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline u32 sorteio(void) {
    D_003F727C.seed = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
    return D_003F727C.seed >> 16;
}

static inline f32 rnd(void) {
    return (f32)(s32)sorteio() * (1.0f / 65536);
}

static inline u32 resto(u32 a, u32 b) {
    return a % b;
}

static inline f32 vdot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vscale(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void zeram(Mat *p) {
    lib_memset(p, 0, sizeof(Mat));
}

static inline void base_ctor(Self *self, char *nome, Src *src, V3 *pos) {
    *pos = *((V3 * (*)(void *))((VE *)(src->vt + 0x8))->fn)((char *)src + ((VE *)(src->vt + 0x8))->d);
    GameObject_construct_00188550(self, nome, pos, 0);
}

Self *MeteorPiece_construct(Self *self, Src *src, s32 arg2) {
    V3 pos;
    V3 d;
    V3 base;
    Mat m;
    f32 len;

    base_ctor(self, D_003E59B8, src, &pos);
    self->vt = D_003C11B8;
    v3set(&self->vel, 0.0f, 0.0f, 0.0f);
    self->h64 = 0;
    self->h65 = src->hA8;
    self->h66 = 0;
    self->h6C = src->hB0;
    self->h78 = src->hC8;
    self->h7C = src->hCC;
    self->h80 = 0;
    v3set(&d, src->dir.x, src->dir.y, 0.0f);
    v3set(&base, 0.0f, -1.0f, 0.0f);
    zeram(&m);
    GameObject_v6(self, 6.0f);
    FUN_00188fd0(self, actor_get_flags(self) | 0x4000200);
    {
        s32 r = resto(sorteio(), 32000) - 0x4000;
        GameObject_v4(self, (s16)(src->ang + r));
    }
    len = sqrtf(vdot(&d, &d));
    FUN_00140f80(&m);
    FUN_001417d8(&m, 2, self->ang);
    FUN_001424a8(&self->vel, &m, &base);
    vscale(&self->vel, len * 0.5f + rnd() * 0.5f);
    if (vdot(&self->vel, &src->dir) < 0.707f) {
        self->vel.x = -self->vel.x;
        self->vel.y = -self->vel.y;
    }
    ((SrcF *)self)->f60 = ((SrcF *)src)->f60 * (rnd() * 0.5f + 0.5f);
    self->h68 = (s16)((rnd() + 0.5f) * 4000.0f);
    self->h70 = 1 << (sorteio() & 3);
    FUN_00181ce8(self);
    self->h84 = lump_get_entry(D_003A9F00, D_003A9F10, 1);
    self->h88 = lump_get_entry(D_003A9F00, D_003A9F20, 1);
    self->h8C = arg2;
    return self;
}
