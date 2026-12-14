/* Construtor: base em FUN_00328220 e estado global zerado. Nomes sao hipoteses. */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef int s64 __attribute__((mode(DI)));

typedef struct {
    u8 pad00[8];
    s32 f08, f0C, f10;
    u8 pad14[0x18];
    s32 f2C;
    s64 f30, f38, f40;
    s16 f48;
    s64 f50, f58, f60, f68, f70, f78, f80, f88;
    u8 pad90[0x400];
    s32 f490;
    s64 f498, f4A0, f4A8;
    u8 pad4B0[0x14];
    s32 f4C4, f4C8;
} FUN_0032a868_Self;

asm(".extern D_003FA120, 4");
asm(".extern D_003FA124, 4");
asm(".extern D_003FA128, 4");
asm(".extern D_003FA130, 8");
asm(".extern D_003FA138, 8");
extern s32 D_003FA120;
extern s32 D_003FA124;
extern s32 D_003FA128;
extern s64 D_003FA130;
extern s64 D_003FA138;
extern void FUN_00328220(void *self);

FUN_0032a868_Self *FUN_0032a868(FUN_0032a868_Self *self)
{
    FUN_00328220(self);
    self->f08 = 0;
    self->f0C = 0;
    self->f10 = 0;
    self->f2C = 0;
    self->f30 = 0;
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->f60 = 0;
    self->f68 = 0;
    self->f70 = 0;
    self->f78 = 0;
    self->f80 = 0;
    self->f88 = 0;
    self->f4C4 = 0;
    self->f4C8 = 0;
    self->f490 = 0;
    self->f498 = 0;
    self->f4A0 = 0;
    self->f4A8 = 0;
    D_003FA130 = 0;
    D_003FA120 = 0;
    D_003FA124 = 0;
    D_003FA128 = 0;
    D_003FA138 = 0;
    return self;
}
