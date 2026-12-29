#include "../include/common.h"

typedef struct {
    s32 obj;
    s32 f4;
} Vaga;

typedef struct {
    u8 pad0[0x8C];
    Vaga vaga[4];
    u8 padAC[0xC];
} Jogador;

extern Jogador D_006C2D60[];
extern s32 FUN_0019f950(s32 i);

s32 FUN_001cd088(s32 a, s32 b)
{
    return FUN_0019f950(D_006C2D60[a].vaga[b].obj);
}
