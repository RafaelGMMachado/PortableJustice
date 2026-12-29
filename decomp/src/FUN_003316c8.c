/* Libera tudo o que o objeto criado pela FUN_00331158 possui. Nomes sao hipoteses. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct { s32 a; s32 b; } Pair;

typedef struct {
    u8 pad00[0x50];
    Pair *items;            /* 0x50 */
    u16 count;              /* 0x54 */
    s16 unk56;
    u8 pad58[0x28];
    u8 unk80[0x10];         /* 0x80 */
    void *unk90;            /* 0x90 */
    void *unk94;            /* 0x94 */
    u8 pad98[0x20];
    u8 sub[8];              /* 0xB8 */
    void *unkC0;            /* 0xC0 */
} Self;

extern void FUN_0033f8d0(void *p);
extern void FUN_003285b0(Self *self);
extern void FUN_00328610(Self *self);
extern void FUN_003317c8(Self *self);
extern void FUN_003315a8(Pair *item);
extern void FUN_0017c808(void *p);
extern void FUN_00340080(void *p);
extern void FUN_0033b238(void *p);
extern void FUN_0017c7e8(void *p);
extern void FUN_0032a900(void *p, s32 flags);
extern void FUN_00331be8(Self *self);

void FUN_003316c8(Self *self)
{
    u16 i;

    FUN_0033f8d0(self->sub);
    FUN_003285b0(self);
    FUN_00328610(self);
    FUN_003317c8(self);
    self->unk56 = 0;
    if (self->items != 0) {
        for (i = 0; i < self->count; i++)
            FUN_003315a8(&self->items[i]);
        if (self->items != 0)
            FUN_0017c808(self->items);
        self->items = 0;
    }
    FUN_00340080(self->unk80);
    if (self->unk94 != 0) {
        FUN_0033b238(self->unk94);
        FUN_0017c7e8(self->unk94);
        self->unk94 = 0;
    }
    if (self->unkC0 != 0) {
        FUN_0017c808(self->unkC0);
        self->unkC0 = 0;
    }
    if (self->unk90 != 0) {
        FUN_0032a900(self->unk90, 3);
        self->unk90 = 0;
    }
    FUN_00331be8(self);
}
