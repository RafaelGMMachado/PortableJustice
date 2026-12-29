#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 a, b; } Par;
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 v[8]; } Bloco32;

typedef struct {
    s32 a;
    s32 b;
    char pad8[0x14];
    s16 c;
    char pad1E[2];
} Slot;

typedef struct {
    void *vt;
    char pad4[0x54];
    void *vt58;
    char pad5C[4];
    s32 f60;
    f32 f64;
    f32 f68;
    s32 f6C;
    s32 f70;
    u16 f74;
    u8 f76;
    char pad77;
    f32 f78;
    f32 f7C;
    Par f80;
    u16 f88;
    char pad8A[2];
    V3 f8C;
    V3 f98;
    u16 fA4;
    char padA6[2];
    char fA8[0x28];
    Slot slot[7];
    u16 f1B0;
    char pad1B2[2];
    char h1B4[4];
    char h1B8[4];
    f32 f1BC[5];
    u64 f1D0;
    u8 f1D8;
    u8 f1D9;
    char pad1DA[2];
    f32 f1DC;
    f32 f1E0;
    f32 f1E4;
    u16 f1E8;
    u16 f1EA;
    u16 f1EC;
    char pad1EE[2];
    f32 f1F0;
    u16 f1F4;
    char pad1F6[2];
    s32 f1F8;
    s32 f1FC;
    u8 f200;
    u8 f201;
    u16 f202;
    char h204[4];
    u16 f208;
    char pad20A[2];
    s32 f20C;
    s32 f210;
    Par f214;
    u16 f21C;
    char pad21E[2];
    Bloco32 f220;
    s32 f240;
    u16 f244;
    u16 f246;
    u16 f248;
    char pad24A[2];
    V3 f24C;
    f32 f258;
    u16 f25C;
    char pad25E[2];
    s32 f260;
    char pad264[4];
    char f268[0x30];
    char f298[0xA8];
    char f340[0xC];
    char f34C[4];
} Self;

extern char D_003BD3A8[];
extern char D_003BD430[];

extern void GameObject_construct_003880a0(Self *self, const Self *src);
extern void ICreature_construct_003881b8(void *dst, const void *src);
extern void FUN_00108308(void *dst, const void *src);
extern void FUN_00174900(void *dst, const void *src);
extern void StandardModel_construct_00388238(void *dst, const void *src);
extern void CreatureBehavior_construct_00388318(void *dst, const void *src);
extern void StandardEffects_construct_003882c0(void *dst, const void *src);
extern void StandardExternalForce_construct_003881d0(void *dst, const void *src);

/* Construtor de copia: chama os construtores das bases e dos membros e copia
 * os demais campos um a um; os sete slots do meio sao zerados. */
Self *Creature_construct_00387590(Self *self, const Self *src)
{
    Slot *s;
    f32 *d;
    const f32 *o;
    s32 i;
    s32 k;

    GameObject_construct_003880a0(self, src);
    ICreature_construct_003881b8(&self->vt58, &src->vt58);
    self->vt58 = D_003BD3A8;
    self->vt = D_003BD430;
    self->f60 = src->f60;
    self->f64 = src->f64;
    self->f68 = src->f68;
    self->f6C = src->f6C;
    self->f70 = src->f70;
    self->f74 = src->f74;
    self->f76 = src->f76;
    self->f78 = src->f78;
    self->f7C = src->f7C;
    self->f80 = src->f80;
    self->f88 = src->f88;
    self->f8C = src->f8C;
    self->f98 = src->f98;
    self->fA4 = src->fA4;
    FUN_00108308(self->fA8, src->fA8);
    s = self->slot;
    for (i = 6; i != -1; i--) {
        s->a = 0;
        s->b = 0;
        s->c = 0;
        s++;
    }
    self->f1B0 = src->f1B0;
    FUN_00174900(self->h1B4, src->h1B4);
    FUN_00174900(self->h1B8, src->h1B8);
    d = self->f1BC;
    k = 4;
    o = src->f1BC;
    do {
        *d++ = *o++;
    } while (--k != -1);
    self->f1D0 = src->f1D0;
    self->f1D8 = src->f1D8;
    self->f1D9 = src->f1D9;
    self->f1DC = src->f1DC;
    self->f1E0 = src->f1E0;
    self->f1E4 = src->f1E4;
    self->f1E8 = src->f1E8;
    self->f1EA = src->f1EA;
    self->f1EC = src->f1EC;
    self->f1F0 = src->f1F0;
    self->f1F4 = src->f1F4;
    self->f1F8 = src->f1F8;
    self->f1FC = src->f1FC;
    self->f200 = src->f200;
    self->f201 = src->f201;
    self->f202 = src->f202;
    FUN_00174900(self->h204, src->h204);
    self->f208 = src->f208;
    self->f20C = src->f20C;
    self->f210 = src->f210;
    self->f214 = src->f214;
    self->f21C = src->f21C;
    self->f220 = src->f220;
    self->f240 = src->f240;
    self->f244 = src->f244;
    self->f246 = src->f246;
    self->f248 = src->f248;
    self->f24C = src->f24C;
    self->f258 = src->f258;
    self->f25C = src->f25C;
    self->f260 = src->f260;
    StandardModel_construct_00388238(self->f268, src->f268);
    CreatureBehavior_construct_00388318(self->f298, src->f298);
    StandardEffects_construct_003882c0(self->f340, src->f340);
    StandardExternalForce_construct_003881d0(self->f34C, src->f34C);
    return self;
}
