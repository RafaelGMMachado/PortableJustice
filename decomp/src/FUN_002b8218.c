#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { void *p; } Handle;
typedef struct { s32 x, y, z; } V3i;

typedef struct {
    /* 0x00 */ void *vtbl;
    /* 0x04 */ Handle h;
    /* 0x08 */ s32 f8;
    /* 0x0C */ s32 fC;
    /* 0x10 */ u8 a[0x30];
    /* 0x40 */ s32 f40;
    /* 0x44 */ s32 f44;
    /* 0x48 */ s32 f48;
    /* 0x4C */ u8 b[0x30];
    /* 0x7C */ V3i v;
} Self;

extern char D_003C3620[];
extern void IMaster_construct_00395570(void *);
extern void handle_set(Handle *, void *);
extern void *lib_memset(void *, s32, u32);

static inline void handle_init(Handle *h) {
    h->p = 0;
}

static inline void v3i_zero(V3i *v) {
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

Self *StandardMaster_construct_002b8218(Self *self) {
    IMaster_construct_00395570(self);
    handle_init(&self->h);
    self->vtbl = D_003C3620;
    handle_set(&self->h, 0);
    self->f8 = 0;
    self->fC = 0;
    lib_memset(self->a, 0, 0x30);
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    lib_memset(self->b, 0, 0x30);
    v3i_zero(&self->v);
    return self;
}
