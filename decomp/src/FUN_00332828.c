/* FUN_00332828: atualiza uma instancia (provavelmente de som/efeito): tick periodico e aplicacao da transformacao. */
#include "../include/common.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    Vec4 a;
    Vec4 b;
    Vec4 c;
} Params; /* 0x30; o float em +0x0C e multiplicado por um fator */

typedef struct {
    Vec4 a;
    Vec4 b;
} Xform; /* 0x20 */

typedef struct {
    char pad0[0x10];
    f32 *scale; /* 0x10 */
} Owner;

typedef struct {
    char pad0[0x54];
    u16 f54;
    char pad56[2];
    u16 f58;
    char pad5A[0x60 - 0x5A];
    s32 state;      /* 0x60 */
    char pad64[0x78 - 0x64];
    u32 last;       /* 0x78 */
    u32 interval;   /* 0x7C */
    char pad80[0x94 - 0x80];
    Owner *owner;   /* 0x94 */
    char pad98[0xB0 - 0x98];
    s32 fB0;        /* 0xB0 */
    s32 active;     /* 0xB4 */
} Obj;

extern u32 D_003FA170;
extern void FUN_00335298(Obj *self);
extern void FUN_003285b0(Obj *self);
extern void FUN_00332418(Obj *self, u16 id, s32 flag);
extern void FUN_00335240(Obj *self);
extern void FUN_00327c50(Params *p);
extern void FUN_00327dd0(Params *dst, Params *src);
extern void FUN_00329640(Xform *x);
extern void FUN_0033b300(Owner *o, Xform *x);
#ifdef __mips__
extern void FUN_003296c0(Xform *out, Xform *a, Xform *b);
#else
/* no PC vale o retorno por valor da definição */
typedef struct { float m[6]; } Matrix23;
extern Matrix23 FUN_003296c0(const void *, const void *);
#define FUN_003296c0(out, a, b) (*(Matrix23 *)(out) = FUN_003296c0(a, b))
#endif
extern void FUN_003297d0(Xform *dst, Xform *src);
extern void FUN_00328aa0(Obj *self, Xform *x, Params *p);

void FUN_00332828(Obj *self, Xform *xf, Params *params) {
    char pad[16];
    Params local;
    Xform owner_xf;
    Xform result;
    Xform tmp;

    if (self == 0) {
        return;
    }
    if (self->state == 1 && self->interval < D_003FA170 - self->last) {
        FUN_00335298(self);
        self->last = D_003FA170;
        if (self->f58 == 0) {
            FUN_003285b0(self);
        }
        FUN_00332418(self, self->f58, 1);
        if (self->f54 == 1 || self->fB0 != 0) {
            FUN_00335240(self);
        }
    }
    if (self->active != 0) {
        FUN_00327c50(&local);
        if (self->owner != 0 && self->owner->scale != 0) {
            if (params != 0) {
                FUN_00327dd0(&local, params);
            }
            params = &local;
            local.a.w *= *self->owner->scale;
        }
        if (self->owner != 0) {
            FUN_00329640(&owner_xf);
            FUN_00329640(&result);
            FUN_0033b300(self->owner, &owner_xf);
            FUN_003296c0(&tmp, xf, &owner_xf);
            FUN_003297d0(&result, &tmp);
            FUN_00328aa0(self, &result, params);
        } else {
            FUN_00328aa0(self, xf, params);
        }
    }
}
