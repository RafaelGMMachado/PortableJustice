#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    void *p;
} Handle;

typedef struct {
    char pad00[0xC];
    const void *vt;
    s32 f10;
    Handle h14;
    Handle h18;
    Handle h1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 b2C, b2D, b2E, b2F, b30;
    u16 h32[8];
    u8 b42[3];
    u8 b45, b46, b47;
    s32 f48;
    s32 f4C;
    u8 b50;
    f32 f54;
    f32 f58;
    s32 f5C;
} Obj;

extern const char D_003B7C18[];
extern void PlayerState_construct_00388370(Obj *, Obj *);
extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);

static inline void h_copy(Handle *d, Handle *s)
{
    d->p = 0;
    handle_set(d, handle_target(s));
}

Obj *PlayerStateAttack_construct_003878c0(Obj *self, Obj *src)
{
    u16 *d;
    u16 *s;
    u8 *d2;
    u8 *s2;
    s32 n;

    PlayerState_construct_00388370(self, src);
    self->vt = D_003B7C18;
    self->f10 = src->f10;
    h_copy(&self->h14, &src->h14);
    h_copy(&self->h18, &src->h18);
    h_copy(&self->h1C, &src->h1C);
    self->f20 = src->f20;
    self->f24 = src->f24;
    self->f28 = src->f28;
    self->b2C = src->b2C;
    self->b2D = src->b2D;
    self->b2E = src->b2E;
    self->b2F = src->b2F;
    self->b30 = src->b30;
    d = self->h32;
    n = 7;
    s = src->h32;
    for (; n != -1; n--)
        *d++ = *s++;
    d2 = self->b42;
    n = 2;
    s2 = src->b42;
    for (; n != -1; n--)
        *d2++ = *s2++;
    self->b45 = src->b45;
    self->b46 = src->b46;
    self->b47 = src->b47;
    self->f48 = src->f48;
    self->f4C = src->f4C;
    self->b50 = src->b50;
    self->f54 = src->f54;
    self->f58 = src->f58;
    self->f5C = src->f5C;
    return self;
}
