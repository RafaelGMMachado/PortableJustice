typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Snd__FUN_002de5c8 {
    char pad0[0x60];
    s32 f60;
    s32 f64;
};
struct Obj__FUN_002de5c8 {
    char pad0[0x49C];
    s32 f49c;
    s32 f4a0;
    s32 f4a4;
    char pad4a8[8];
    s32 f4b0;
    char pad4b4[0x58];
    struct Snd__FUN_002de5c8 *f50c;
    char pad510[0x4D4];
    char f9e4[4];
};

extern char D_003E7910[];
extern char D_003E7A00[];
struct Clk__FUN_002de5c8 { s32 n; };
extern struct Clk__FUN_002de5c8 D_003F736C;
void FUN_001a5bd0(void *);
void FUN_001a5a88(void *, void *, void *, f32);
void FUN_002cc230(void *, s32);

void FUN_002de5c8(struct Obj__FUN_002de5c8 *o)
{
    if (o->f49c != 0 && o->f4a4 == 2 && o->f4a0 <= 0) {
        o->f49c = 0;
        FUN_001a5bd0(o->f9e4);
        FUN_001a5a88(D_003E7910, D_003E7A00, o, 1.0f);
        o->f4a4 = 3;
        o->f50c->f64 = 0;
        { struct Snd__FUN_002de5c8 *s = o->f50c; s->f64 = 1; s->f60 = D_003F736C.n; }
        o->f4b0 = 1;
        FUN_002cc230(o, 0);
    }
}
