/* FUN_0022a230: SpellStanceOfSteel, atualizacao por quadro: chama o metodo do estado atual; estado invalido
   avisa e chama o metodo virtual 2 (fim da habilidade, hipotese). */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void (*f)(void *);
} VEntry;

typedef struct StanceOfSteel {
    u8 pad0[0x2C];
    VEntry *vt; /* 0x2C */
    s32 state;  /* 0x30 */
} StanceOfSteel;

extern char D_003DDFC8[];
extern void debug_print(s32, const char *, ...);
extern void FUN_00229e90(StanceOfSteel *);
extern void FUN_0022a088(StanceOfSteel *);

extern void FUN_0022a2c0(void *);
void SpellSupersonicEvade_v4(StanceOfSteel *self, BYREF_PARAM(V3, v))
{ BYREF_LOCAL(V3, v)
    switch (self->state) {
    case 0:
        FUN_00229e90(self);
        break;
    case 1:
        FUN_0022a088(self);
        break;
    default:
        debug_print(0x2, D_003DDFC8);
        FUN_0022a2c0((void *)((char *)self));
        break;
    }
}
