#include "../include/common.h"

/* Define o ângulo dos 12 filhos e despacha a atualização conforme as flags (hipótese). */
typedef struct VEntry {
    s16 d;
    s16 pad;
    void (*f)(void *, s32);
} VEntry;

typedef struct Filho {
    char *vt;
} Filho;

typedef struct Obj {
    s64 flags;          /* 0x00 */
    s32 f8;             /* 0x08 */
    s32 fC;
    s32 f10;
    s32 f14;            /* 0x14 */
    char pad18[0x34];
    Filho *filho[12];   /* 0x4C */
} Obj;

extern void FUN_00311e38(Obj *);
extern void FUN_00311f30(Obj *);
extern void FUN_00312348(Obj *);

static inline void set_angulo(Filho *o, s32 a)
{
    VEntry *e = (VEntry *)(o->vt + 0x20);

    e->f((char *)o + e->d, a);
}

void FUN_00311748(Obj *self)
{
    set_angulo(self->filho[0], -0x787D);
    set_angulo(self->filho[1], -0x5FD5);
    set_angulo(self->filho[2], -0x4794);
    set_angulo(self->filho[3], -0x38F3);
    set_angulo(self->filho[4], -0x1ECC);
    set_angulo(self->filho[5], -0xAAA);
    set_angulo(self->filho[6], 0xAAA);
    set_angulo(self->filho[7], 0x1ECC);
    set_angulo(self->filho[8], 0x38F3);
    set_angulo(self->filho[9], 0x4794);
    set_angulo(self->filho[10], 0x5FD5);
    set_angulo(self->filho[11], 0x787D);
    if (self->f8 != 0) {
        if (self->flags & 4)
            FUN_00311f30(self);
        else if (self->flags & 8)
            FUN_00312348(self);
        else
            FUN_00311e38(self);
    } else {
        if (self->flags & 8) {
            if (self->f14 != 0)
                FUN_00312348(self);
            else
                FUN_00311e38(self);
        } else {
            FUN_00311e38(self);
        }
    }
}
