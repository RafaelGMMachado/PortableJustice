/* Imprime as mensagens de relatorio do objeto e percorre a lista em +0xB8. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;
typedef short s16;
typedef unsigned char u8;

typedef struct { s16 delta; s16 pad; void (*fn)(void *self, s32 arg); } FUN_001a79a8_Slot;
typedef struct { u8 pad00[0x88]; FUN_001a79a8_Slot slot88; } FUN_001a79a8_Vtbl;
typedef struct { FUN_001a79a8_Vtbl *vtbl; u8 pad04[0xB4]; u8 listB8[4]; } FUN_001a79a8_Self;

extern s32 D_003F736C;
extern const char D_003D3D38[];
extern const char D_003D3D68[];
extern const char D_003D3D78[];
extern const char D_003D3DB0[];
extern const char D_003D3DF8[];
extern void debug_print(s32 type, const char *message, ...);
extern void FUN_001a7930(void);
extern void FUN_0017d1e8(void *list, void (*fn)(void));

void StringManagerImpl_v18(FUN_001a79a8_Self *self)
{
    debug_print(0x20, D_003D3D38, D_003F736C);
    self->vtbl->slot88.fn((u8 *)self + self->vtbl->slot88.delta, 0);
    debug_print(0x20, D_003D3D68);
    debug_print(0x20, D_003D3D78);
    debug_print(0x20, D_003D3DB0);
    FUN_0017d1e8(self->listB8, FUN_001a7930);
    debug_print(0x20, D_003D3DF8);
}
