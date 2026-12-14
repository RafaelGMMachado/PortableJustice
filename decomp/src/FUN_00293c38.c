/* Construtor derivado: base, vtable, membro em +0x14 (dois zeros + bloco de 0x30 bytes zerado),
 * orientacao padrao (posicao zero, "cima" = +Y), liga o bit 36 das flags do dono. */
#include "../include/common.h"

typedef struct V3 {
    float x;
    float y;
    float z;
    int pad;
} V3;

typedef struct Member00293c38 {
    int f0;
    int f4;
    char data[0x30];
} Member00293c38;

typedef struct Aux00293c38 {
    char pad0[0xC];
    float unkC;
} Aux00293c38;

typedef struct Obj00293c38 {
    int unk0;
    Aux00293c38 *aux;
    int flags;
    int unkC;
    const void *vtable;
    Member00293c38 member;
} Obj00293c38;

extern void FUN_0027e0d8(Obj00293c38 *self, void *owner);
extern void *FUN_00374bec(void *dst, int value, int size);
extern void FUN_00383760(Member00293c38 *member, V3 *pos, V3 *up);
extern s64 FUN_00188fc8(void *owner);
extern void FUN_00188fd0(void *owner, s64 flags);
extern char D_003BECA8[];

static inline void V3_set(V3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj00293c38 *FUN_00293c38(Obj00293c38 *self, void *owner)
{
    Member00293c38 *member = &self->member;
    V3 pos;
    V3 up;

    FUN_0027e0d8(self, owner);
    self->member.f0 = 0;
    self->vtable = D_003BECA8;
    member->f4 = 0;
    FUN_00374bec(self->member.data, 0, 0x30);
    V3_set(&pos, 0.0f, 0.0f, 0.0f);
    V3_set(&up, 0.0f, 1.0f, 0.0f);
    FUN_00383760(member, &pos, &up);
    FUN_00188fd0(owner, FUN_00188fc8(owner) | ((s64)0x8000 << 21));
    self->flags |= 4;
    self->aux->unkC = 40.0f;
    return self;
}
