/* Envia o banco de som carregado do EE para a memoria da SPU2 em blocos de 4 KiB. Nomes sao
   hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 pad00[0x2C]; s32 size; u8 data[1]; } Bank;

extern s32 D_003FB0A0;
extern char D_003D3578[];
extern char D_003D3590[];
extern char D_003D35C0[];
extern char D_003D35E0[];
extern char D_003D3600[];

extern void FUN_001a1800(void);
extern void FUN_001a1828(void);
extern u8 *FUN_0017b478(s32 size, const char *tag);
extern void heap_free(u8 *p);
extern void FUN_001a43d0(const char *message);
extern void lib_memcpy(u8 *dst, const u8 *src, s32 n);
extern void FlushCache(s32 mode);
extern s32 iop_copy_memory(u8 *src, s32 dst, s32 size, s32 flag);
extern s32 sceSdRemote(s32 channel, s32 command, ...);

void FUN_001a4180(Bank *bank, s32 address)
{
    u8 *buffer;
    u8 *p;
    s32 left;

    FUN_001a1800();
    buffer = FUN_0017b478(bank->size, D_003D3578);
    if (buffer == 0)
        FUN_001a43d0(D_003D3590);
    p = buffer;
    lib_memcpy(buffer, bank->data, bank->size);
    FlushCache(0);
    left = (bank->size + 0x3F) & ~0x3F;
    while (left > 0) {
        s32 chunk = left <= 0x1000 ? left : 0x1000;

        left -= chunk;
        if (iop_copy_memory(p, D_003FB0A0, chunk, 1) == -1)
            FUN_001a43d0(D_003D35C0);
        if (sceSdRemote(1, 0x80D0, 0, 0, D_003FB0A0, address, chunk) == -1)
            FUN_001a43d0(D_003D35E0);
        if (sceSdRemote(1, 0x80F0, 0, 1) == -1)
            FUN_001a43d0(D_003D3600);
        p += chunk;
        address += chunk;
    }
    heap_free(buffer);
    FUN_001a1828();
}
