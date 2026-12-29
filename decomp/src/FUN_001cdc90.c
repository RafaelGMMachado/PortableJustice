#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct H { char p[12]; char *w; } H;
typedef struct Obj {
    char p0[0xC];
    char *vt;       /* 0x0C */
    s32 f10;
    H *h14;
    H *h18;
    H *h1c;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 f2c;
    u8 f2d;
    char p2e[0x47 - 0x2e];
    u8 f47;
    char p48[0x54 - 0x48];
    f32 f54;
    f32 f58;
} Obj;

extern void handle_set(H **, char *);
extern Obj *PlayerState_construct_0038d2a8(Obj *);
extern s8 D_003B7C18[];

static inline void hzero(H **h) { *h = 0; }
static inline void hset(H **h, char *x) { handle_set(h, x); }

Obj *PlayerStateAttack_construct_001cdc90(Obj *self) {
    PlayerState_construct_0038d2a8(self);
    hzero(&self->h14);
    self->vt = (char *)D_003B7C18;
    hset(&self->h14, 0);
    hzero(&self->h18);
    hset(&self->h18, 0);
    hzero(&self->h1c);
    hset(&self->h1c, 0);
    self->f20 = 0;
    self->f2d = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f10 = 0;
    self->f54 = 1.0f;
    self->f58 = 1.0f;
    hset(&self->h14, 0);
    hset(&self->h18, 0);
    hset(&self->h1c, 0);
    self->f2c = 4;
    self->f47 = 0;
    return self;
}
