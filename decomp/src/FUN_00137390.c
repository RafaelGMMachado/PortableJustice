/* g++ 2.95 constructor shape (hypothesis). */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct Target {
    char pad0[0x3E8];
    s32 f3E8;
};
struct Flags {
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
};
union F14 {
    u8 byte;
    struct Flags w;
};
struct Self {
    s32 f0;
    s32 handle;
    void *vtbl;
    s32 fC;
    f32 f10;
    union F14 f14;
};

extern char D_003B2DE8[];
extern void FUN_0011b358(struct Self *);
extern struct Target *FUN_0025a298(void *);

struct Self *FUN_00137390(struct Self *self, s32 a1, s32 a, s32 b, f32 x)
{
    FUN_0011b358(self);
    self->vtbl = D_003B2DE8;
    self->fC = a;
    self->f10 = x;
    self->f14.byte = (self->f14.byte | 1) & 0xF9;
    FUN_0025a298(&self->handle)->f3E8 = 1;
    self->f14.w.b2 = (b != 0);
    return self;
}
