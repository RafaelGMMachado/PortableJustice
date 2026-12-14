typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Member {
    void *vt;           /* 0x00 */
    u8 b4;              /* 0x04 */
} Member;

typedef struct Obj {
    void *vt;                       /* 0x000 */
    u8 pad4[0x58 - 0x4];
    u8 m58[0x70 - 0x58];            /* 0x058 */
    u8 m70[0x238 - 0x70];           /* 0x070 */
    u8 m238[0x268 - 0x238];         /* 0x238 */
    u8 m268[0x2A8 - 0x268];         /* 0x268 */
    Member m2a8;                    /* 0x2A8 */
    u8 m2b0[4];                     /* 0x2B0 */
} Obj;

extern void FUN_00188550(Obj *, void *, V3, s32);
extern void FUN_002b6ba8(void *);
extern void FUN_00266b38(void *, Obj *);
extern void FUN_002bf378(void *);
extern void FUN_002bf538(void *);
extern void FUN_003941f0(Member *);
extern void FUN_002bf958(void *);
extern void FUN_00258288(Obj *);
extern u64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void FUN_00181df0(Obj *);
extern s8 D_003BC478[];
extern s8 D_003BC5E8[];

static inline void member_ctor(Member *m) {
    FUN_003941f0(m);
    m->vt = D_003BC5E8;
    m->b4 = 0;
}

Obj *FUN_002674d8(Obj *self, void *p2c, V3 pos, s32 i30) {
    FUN_00188550(self, p2c, pos, i30);
    self->vt = D_003BC478;
    FUN_002b6ba8(self->m58);
    FUN_00266b38(self->m70, self);
    FUN_002bf378(self->m238);
    FUN_002bf538(self->m268);
    member_ctor(&self->m2a8);
    FUN_002bf958(self->m2b0);
    FUN_00258288(self);
    FUN_00188fd0(self, FUN_00188fc8(self) | 0x8200);
    FUN_00181df0(self);
    return self;
}
