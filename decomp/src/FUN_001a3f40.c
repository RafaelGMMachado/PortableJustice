/* Reinicia o som: solta as 32 vozes, para os 3 canais de stream e libera os 43 enlaces.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct Ent { u32 x0; s8 alive; char p5[0x4B]; };
struct Link { u32 x0; u16 flags; s16 slot; s16 id; char pA[10]; };
struct Bit { s8 word; s8 bit; };
struct BS { u32 v[2]; };
struct Cmd { s32 chan; s32 b; s32 c; s32 d; };

extern struct Ent D_00696A10[];
extern struct Link D_006979D8[];
extern struct Bit D_003A5C68[];
extern struct BS D_003FB088;
extern struct BS D_003FB090;
extern s32 FUN_001a0e20(s32, void *, s32);

static inline void freeLink(s32 h)
{
    D_003FB090.v[D_003A5C68[h].word] |= 1 << D_003A5C68[h].bit;
    D_003FB088.v[D_003A5C68[h].word] &= ~(1 << D_003A5C68[h].bit);
    D_006979D8[h].flags = 0;
}

void sound_reset(void)
{
    s32 i, j, k;
    struct Cmd cmd;

    for (i = 0; i < 32; i++)
        D_00696A10[i].alive = 0;
    for (j = 0; j < 3; j++) {
        cmd.chan = j;
        FUN_001a0e20(0x60, &cmd, sizeof(cmd));
    }
    for (k = 0; k < 43; k++)
        freeLink(k);
}
