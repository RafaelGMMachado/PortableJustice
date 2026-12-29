#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Group { s8 bit; u8 pad1; u16 off; } __attribute__((packed)) Group;
typedef struct Slot { s32 w[4]; } Slot;
typedef struct Info { s8 n; u8 pad[15]; } Info;
typedef struct Table { u8 pad0[0x30]; u16 count; u8 pad32[0x60 - 0x32]; u16 dataSlot; } Table;

extern u32 D_003A57E0[];
extern void lib_memset(void *, s32, s32);
extern void FUN_00180d78(s32, s32);

static inline Slot *slot(Table *t, s32 i) { return (Slot *)t + i; }

#ifdef __mips__
#define GROUP_BIT(bit) (1 << (bit))
void FUN_00180e30(Table *self, s32 mask)
#else
/* A máscara chega ao console com 64 bits, e o grupo 31, estendido com sinal, também testa os 32 de cima. */
#define GROUP_BIT(bit) ((long long)(s32)(1u << ((bit) & 31)))
void FUN_00180e30(Table *self, long long mask)
#endif
{
    s32 base;
    s32 i;
    s32 n;
    s32 j;
    char *data;
    char *p;
    char *hdr;
    Group *g;
    Group e;
    u16 cnt;

    lib_memset(D_003A57E0, 0xFF, 0x200);
    if (self->count != 0) {
        base = 0;
        hdr = (char *)slot(self, self->count);
        p = (char *)self + self->dataSlot * 16;
        p += 16;
        data = p;
        n = *(s8 *)hdr;
        g = (Group *)(hdr + 1);
        for (i = 0; i < n; i++) {
            e = g[i];
            p += 4;
            do {
                p += 4;
                cnt = *(u16 *)p;
                p += cnt * 8 + 12;
                if (e.bit != -1 && !(GROUP_BIT(e.bit) & mask)) {
                    for (j = 0; j < cnt; j++) FUN_00180d78(base + j, 0);
                }
                base += cnt;
            } while (cnt == 45 && *(s32 *)p != 0);
            p = data + e.off * 8;
        }
    }
}
