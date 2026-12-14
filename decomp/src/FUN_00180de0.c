/* FUN_00180de0: testa o bit i do mapa de bits D_003A57E0. */
typedef int s32;
typedef unsigned int u32;

extern u32 D_003A57E0[];

s32 FUN_00180de0(s32 i)
{
    return (D_003A57E0[i >> 5] & (1 << (i & 0x1F))) != 0;
}
