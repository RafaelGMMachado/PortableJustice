/* FUN_001cd158: mascara de botao do jogador para a acao dada (-1 se a acao nao existe). Nomes sao hipoteses. */
typedef int s32; typedef unsigned int u32;

extern s32 D_003FACE0[2];
extern s32 D_003FACE8[2];
extern s32 D_003FACF0[2];
extern s32 D_003FACF8[2];
extern s32 D_003FAD00[2];

s32 FUN_001cd158(s32 player, u32 action) {
    switch (action) {
    case 0:
        return D_003FACE0[player];
    case 1:
        return D_003FACE8[player];
    case 2:
        return D_003FACF0[player];
    case 3:
        return D_003FACF8[player];
    case 4:
        return D_003FAD00[player];
    }
    return -1;
}
