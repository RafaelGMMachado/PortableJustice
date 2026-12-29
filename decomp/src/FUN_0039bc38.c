#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_0039bc38;
struct Obj__FUN_0039bc38 {
    void *h0;
    void *h4;
    f32 f8;
    f32 fc;
    s32 f10;
    V3__FUN_0039bc38 v;
    s32 f20;
    s32 f24;
};

void *handle_target(void *);
void handle_set(void *, void *);

static inline void hcopy(void **d, void **s)
{
    *d = 0;
    handle_set(d, handle_target(s));
}

struct Obj__FUN_0039bc38 *FUN_0039bc38(struct Obj__FUN_0039bc38 *self, struct Obj__FUN_0039bc38 *src)
{
    hcopy(&self->h0, &src->h0);
    hcopy(&self->h4, &src->h4);
    self->f8 = src->f8;
    self->fc = src->fc;
    self->f10 = src->f10;
    self->v = src->v;
    self->f20 = src->f20;
    self->f24 = src->f24;
    return self;
}
