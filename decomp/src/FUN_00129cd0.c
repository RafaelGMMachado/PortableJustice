#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj {
    char pad0[8];
    char *vt;            /* 0x08 */
    V3 pos;              /* 0x0C */
    s16 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    char nomes[10][0x100] __attribute__((aligned(4)));   /* 0x28 */
} Obj;

extern char D_003B4740[];
extern char D_003CACC8[] __attribute__((aligned(4)));
extern char D_003CACE0[] __attribute__((aligned(4)));
extern char D_003CAD10[] __attribute__((aligned(4)));
extern char D_003CAD30[] __attribute__((aligned(4)));
extern char D_003CAD60[] __attribute__((aligned(4)));
extern char D_003CAD88[] __attribute__((aligned(4)));
extern char D_003CADC0[] __attribute__((aligned(4)));
extern char D_003CADF0[] __attribute__((aligned(4)));
extern char D_003CAE30[] __attribute__((aligned(4)));
extern char D_003CAE70[] __attribute__((aligned(4)));

extern void Effect_construct(Obj *, char *);

/* Construtor: base, vtable, posicao e os nomes dos dez recursos. */
Obj *EffectSpecialText_construct(Obj *self, char *actor, V3 *pos)
{
    Effect_construct(self, actor);
    self->vt = D_003B4740;
    self->pos = *pos;
    self->f18 = 0;
    self->f1C = 0;
    self->f20 = 0;
    self->f24 = 0;
    __builtin_memcpy(self->nomes[0], D_003CACC8, 17);
    __builtin_memcpy(self->nomes[1], D_003CACE0, 47);
    __builtin_memcpy(self->nomes[2], D_003CAD10, 30);
    __builtin_memcpy(self->nomes[3], D_003CAD30, 48);
    __builtin_memcpy(self->nomes[4], D_003CAD60, 38);
    __builtin_memcpy(self->nomes[5], D_003CAD88, 51);
    __builtin_memcpy(self->nomes[6], D_003CADC0, 48);
    __builtin_memcpy(self->nomes[7], D_003CADF0, 62);
    __builtin_memcpy(self->nomes[8], D_003CAE30, 57);
    __builtin_memcpy(self->nomes[9], D_003CAE70, 33);
    return self;
}
