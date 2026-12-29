/* Construtor de um objeto com vetor de `count` pares. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef int s64 __attribute__((mode(DI)));

typedef struct { s32 a; s32 b; } Pair;

typedef struct {
    s32 unk0;               /* 0x00 */
    u8 pool[0x48];          /* 0x04 */
    s32 unk4C;              /* 0x4C */
    Pair *items;            /* 0x50 */
    u16 count;              /* 0x54 */
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    s32 unk5C;
    s32 unk60;
    s32 pad64;
    s64 unk68;              /* 0x68 */
    s64 unk70;              /* 0x70 */
    s32 unk78;
    s32 unk7C;
    u8 unk80[4];            /* 0x80 */
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    u8 matrix[0x18];        /* 0x98 */
    s32 unkB0;
    s32 unkB4;
    u8 sub[4];              /* 0xB8 */
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
} Self;

extern const char D_003ED880[];
extern void MemPool_construct(void *pool, const char *name, s32 size, s32 count, s32 flag);
extern void FUN_0033fde0(void *p);
extern void FUN_00329640(void *m);
extern void FUN_0033f738(void *p);
extern void *FUN_0017c7a0(s32 size);
extern s32 FUN_0031c6a0(void);
extern void FUN_0033f790(void *p);

Self *FUN_00331158(Self *self, u16 count)
{
    u16 i;

    MemPool_construct(self->pool, D_003ED880, 40, 4, 1);
    self->unk0 = 0;
    self->unk4C = 0;
    FUN_0033fde0(self->unk80);
    FUN_00329640(self->matrix);
    FUN_0033f738(self->sub);
    self->count = count;
    self->items = FUN_0017c7a0(count * 8);
    self->unk56 = 0;
    self->unk58 = 0;
    self->unk5A = 0;
    for (i = 0; i < count; i++) {
        self->items[i].a = 0;
        self->items[i].b = 0;
    }
    self->unk60 = 1;
    self->unk5C = 1;
    self->unk68 = 1;
    self->unk78 = FUN_0031c6a0();
    self->unk7C = 0;
    self->unk84 = 0;
    self->unk88 = 0;
    self->unk8C = 0;
    self->unk90 = 0;
    self->unk94 = 0;
    FUN_0033f790(self->sub);
    self->unkB4 = 1;
    self->unkB0 = 0;
    self->unk70 = 0;
    self->unkBC = 0;
    self->unkC0 = 0;
    self->unkC4 = 0;
    return self;
}
