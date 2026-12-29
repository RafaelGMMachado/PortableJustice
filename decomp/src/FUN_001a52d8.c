/* Reinicia o som: canais, pedidos e vozes de prioridade até o limite. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7FBC, 1");
asm(".extern D_003F7FA4, 4");

typedef struct Ent {
    u32 x0;
    s8 alive;       /* 0x04 */
    u8 p5;
    u16 x6;
    void *obj;
    u8 pC[0x1C];
    void *link;     /* 0x28 */
    f32 pos[3];
    u16 idx;        /* 0x38 */
    u8 x3A[0x16];
} Ent;              /* 0x50 */

typedef struct Link {
    s32 x0;
    u16 flags;      /* 0x04 */
    u8 p6[0xE];
} Link;             /* 0x14 */

typedef struct Bank {
    char pad0[0xC];
    s32 size;       /* 0x0C */
    s8 level;       /* 0x10 */
} Bank;             /* 0x14 */

typedef struct Bit { s8 word, bit; } Bit;
typedef struct BS { u32 v[2]; } BS;
typedef struct Msg { s32 a, b, c, d; } Msg;

extern char D_003D37C8[];
extern char D_00697420[];
extern s8 D_003F7FBC;
extern s32 D_003F7FA4;
extern s32 D_003FB07C;
extern Bit D_003A5C68[];
extern BS D_003FB088;
extern BS D_003FB090;
extern Link D_006979D8[];
extern Bank D_00697D38[];
extern Ent D_00696A10[];

extern void debug_print(s32, const char *, ...);
extern void *lib_memset(void *, s32, s32);
extern void FUN_001a5a30(s32);
extern void FUN_001a30b0(s32);
extern void FUN_001a5a10(s32);
extern void FUN_001a4038(s32);
extern void list_free_all(void *);
extern s32 FUN_001a0e20(s32, void *, s32);
extern void FUN_001a15f8(s32);
extern void sound_flush_voices(void);

void FUN_001a52d8(s32 level)
{
    s32 i, j, k, n, first, found;
    Msg m;

    debug_print(8, D_003D37C8);
    lib_memset(D_00697420, 0, 0x480);
    D_003F7FBC = 0;
    FUN_001a5a30(1);
    FUN_001a30b0(0);
    FUN_001a5a10(0);
    for (i = 0; i < 43; i++) {
        D_003FB090.v[D_003A5C68[i].word] |= 1 << D_003A5C68[i].bit;
        D_003FB088.v[D_003A5C68[i].word] &= ~(1 << D_003A5C68[i].bit);
        D_006979D8[i].x0 = 0;
        D_006979D8[i].flags = 0;
    }
    first = D_003F7FA4;
    found = 0;
    for (j = 0; j < D_003F7FA4; j++) {
        if (D_00697D38[j].level <= level) {
            if (!found) {
                first = j;
                found = 1;
            }
            D_003FB07C -= D_00697D38[j].size;
        }
    }
    D_003F7FA4 = first;
    for (k = 0; k < 32; k++) {
        if (D_00696A10[k].alive)
            FUN_001a4038(k | (D_00696A10[k].idx << 8) | 0x8000);
        list_free_all(&D_00696A10[k].link);
    }
    m.b = 0;
    m.a = 0;
    FUN_001a0e20(0x70, &m, 0x10);
    m.a = 1;
    FUN_001a0e20(0x70, &m, 0x10);
    m.a = 2;
    FUN_001a0e20(0x70, &m, 0x10);
    for (n = 0; n < 3; n++)
        FUN_001a15f8(n);
    sound_flush_voices();
}
