typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Sub { s32 v; };
struct Obj {
    char pad[0x59C];
    f32 t;
    char pad2[0x8];
    struct Sub *p;
};
extern char D_003D5E48[];
extern char D_003D5E60[];
extern char D_003D5E78[];
extern s32 FUN_001cd0c0(struct Sub *);
extern f32 FUN_001ac7d0(s32, s32, s32, char *);

f32 FUN_001bf428(struct Obj *o) {
    s32 h;
    if (o->t < 0.0f) {
        h = FUN_001cd0c0(o->p) & 0xFF;
        o->t = FUN_001ac7d0(o->p->v, h, 2, D_003D5E48);
        o->t = o->t + FUN_001ac7d0(o->p->v, h, 4, D_003D5E60);
        o->t = o->t + FUN_001ac7d0(o->p->v, h, 6, D_003D5E78);
    }
    return o->t;
}
