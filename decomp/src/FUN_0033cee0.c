#include "../include/function_names.h"
#include "../include/common.h"

/* Construtor de um objeto visual a partir de um descritor (hipotese). */
struct Def30__FUN_0033cee0 {
    char p0[0x54];
    u16 h54;
};
struct Desc__FUN_0033cee0 {
    s32 f0;
    u16 h4;
    char p6[0x12];
    f32 v[4];
    s32 f28;
    s32 f2c;
    struct Def30__FUN_0033cee0 *f30;
};
struct Obj__FUN_0033cee0;
struct Sub__FUN_0033cee0 {
    char p0[0x4C];
    struct Obj__FUN_0033cee0 *f4c;
    char p50[0x6C];
    struct Obj__FUN_0033cee0 *fbc;
};
struct Obj__FUN_0033cee0 {
    char p0[0x28];
    s32 f28;
    char *vt;
    struct Sub__FUN_0033cee0 *sub;
    char p34[4];
};
extern char D_003C7EB8[];
extern void FCharacter_construct(struct Obj__FUN_0033cee0 *self, s32 type, u16 id);
extern void FUN_00329640(void *m);
extern void *FUN_0017c778(s32 size);
extern struct Sub__FUN_0033cee0 *FUN_00331158(void *mem, u16 id);
extern void FUN_00331390(struct Sub__FUN_0033cee0 *sub, struct Def30__FUN_0033cee0 *def);
extern void FUN_00331328(struct Sub__FUN_0033cee0 *sub, s32 v);
extern void FUN_00327af8(struct Obj__FUN_0033cee0 *self, f32 a, f32 b, f32 c, f32 d);

struct Obj__FUN_0033cee0 *FSprite_construct_0033cee0(struct Obj__FUN_0033cee0 *self, struct Desc__FUN_0033cee0 *desc, s32 extra)
{
    FCharacter_construct(self, 3, desc->h4);
    self->vt = D_003C7EB8;
    FUN_00329640(self->p34);
    self->sub = FUN_00331158(FUN_0017c778(0xC8), desc->f30->h54);
    FUN_00331390(self->sub, desc->f30);
    self->sub->fbc = self;
    if (extra != 0)
        FUN_00331328(self->sub, extra);
    self->f28 = 0;
    if (desc->f28 != 0) {
        f32 *v = desc->v;
        FUN_00327af8(self, v[0], v[2], v[1], v[3]);
    }
    if (self->sub != 0)
        self->sub->f4c = self;
    return self;
}
