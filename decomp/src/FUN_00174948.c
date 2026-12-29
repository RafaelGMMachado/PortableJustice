#include "../include/function_names.h"
#include "../include/common.h"

/* Confere os ponteiros da tabela de blocos do alocador e para o jogo se algum estiver fora. Nomes sao hipoteses. */
typedef struct Node {
    struct Node *prev;
    u32 data;
    struct Node *next;
    u32 end;
} Node;

extern Node D_0057DF98[];
extern Node D_005AD998[];
extern char D_003D0248[];

extern void debug_print(s32, const char *, ...);

#define FAIL() (FUN_00380ec0(0x800, D_003D0248, file, line), *(s32 *)0 = 0)
#define CHECK_NODE(p) if ((p) != 0 && ((p) < (Node *)D_0057DF98 || (p) > (Node *)D_005AD998)) FAIL()
#define CHECK_MEM(v) if ((v) != 0 && !((v) >= 0x100000 && (v) <= 0x8000000) && !((v) >= 0x70000000 && (v) <= 0x70004000)) FAIL()

void FUN_00174948(const char *file, s32 line)
{
    s32 i;

    for (i = 0; i < 0x2FA0; i++) {
        CHECK_NODE(D_0057DF98[i].prev);
        CHECK_MEM(D_0057DF98[i].data);
        CHECK_NODE(D_0057DF98[i].next);
        CHECK_MEM(D_0057DF98[i].end);
    }
}
