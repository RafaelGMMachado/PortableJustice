/* FUN_001e67c0: construtor de Power::Buff. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Self {
    s32 f00;
    s32 f04;
    char *vt;            /* 0x08 */
    s32 f0C;
    s32 f10;
    s32 start;           /* 0x14 */
    u8 kind;             /* 0x18 */
    char *name;          /* 0x1C */
} Self;

extern char D_003B8BC8[];
extern struct { s32 t; } D_003F736C;
extern char D_003D9718[];
extern char D_003F8A20[];

extern void Effect_construct(Self *, void *);
extern void debug_print(s32, char *, ...);

Self *Power_Buff_construct(Self *self, void *actor, s32 a2, u8 kind, s32 a4, char *name)
{
    Effect_construct(self, actor);
    self->vt = D_003B8BC8;
    self->f0C = a2;
    self->f10 = a4;
    self->start = D_003F736C.t;
    self->kind = kind;
    self->name = name;
    if (name == 0) {
        debug_print(0x1000, D_003D9718);
        self->name = D_003F8A20;
    }
    return self;
}
