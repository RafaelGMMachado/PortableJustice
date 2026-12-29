/* StaticFire: valores iniciais do fogo parado e anel de particulas (proprio ou alocado).
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Part { u16 unk0[3]; u16 x; u16 y; } Part;

typedef struct StaticFire {
    void *vt;
    s16 angle;      /* 0x04 */
    s16 pad6;
    f32 radius;     /* 0x08 */
    s32 fC;
    u8 b10;         /* 0x10 */
    char pad11[0x47];
    f32 time;       /* 0x58 */
    f32 f5C;        /* 0x5C */
    f32 f60;        /* 0x60 */
    char pad64[0xC];
    f32 f70;        /* 0x70 */
    f32 f74;        /* 0x74 */
    s8 b78;         /* 0x78 */
    char pad79[2];
    s8 big;         /* 0x7B */
    s8 low;         /* 0x7C */
    char pad7D;
    s16 dx;         /* 0x7E */
    s16 dy;         /* 0x80 */
    s16 count;      /* 0x82 */
    s16 tail;       /* 0x84 */
    s16 head;       /* 0x86 */
    s32 f88;        /* 0x88 */
    char pad8C[0x3C];
    Part own[100];  /* 0xC8 */
    Part *parts;    /* 0x4B0 */
} StaticFire;

extern char D_003CBBB8[];
extern u32 FUN_00188c60(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_0014b070(StaticFire *, s32);
extern void FUN_00181ce8(void *);
extern void *FUN_0017b478(s32 size, const char *tag);

void FUN_0014a200(StaticFire *self)
{
    self->angle = 0;
    self->radius = 16.0f;
    self->b10 = 60;
    self->tail = 0;
    self->head = 0;
    self->time = (f32)(s32)(FUN_00188c60(self) % 300u);
    self->f74 = 25000.0f;
    self->b78 = 0;
    self->f70 = 1.0f;
    self->f60 = 1.0f;
    self->f88 = -1;
    FUN_00188fd0(self, actor_get_flags(self) | 0x40200);
    FUN_0014b070(self, self->angle);
    FUN_00181ce8(self);
    if (self->big) {
        self->count = 250;
        self->parts = FUN_0017b478(2500, D_003CBBB8);
        self->f5C = 600.0f;
    } else {
        self->count = 100;
        self->parts = self->own;
        self->f5C = 480.0f;
        if (self->low)
            self->f5C = 240.0f;
    }
}
