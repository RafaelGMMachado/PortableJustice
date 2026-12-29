typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 v; f32 dv; s32 f8; s16 n; s16 fE; u8 pad10[0x10]; } Layer;
typedef struct { u8 pad0[0xAC]; s8 count; u8 padAD[0xC0 - 0xAD]; Layer layer[8]; } Anim;
typedef struct { Anim *anim; } Cls;

static inline void fade(Cls *c, s32 i, f32 v, f32 dv) {
    c->anim->layer[i].n = 0;
    c->anim->layer[i].v = v;
    c->anim->layer[i].dv = dv;
}

void FUN_001d25b0(Cls *self) {
    s32 i;
    for (i = 4; i <= self->anim->count - 1; i++)
        fade(self, i, 1.0f, -1.0f / 12.0f);
}
