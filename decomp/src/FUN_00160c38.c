#include "../include/function_names.h"
struct PlayerSlot { int character; char pad[0xB4]; };
struct Row { int v[6]; };
extern struct PlayerSlot D_006C2D60[];
extern struct Row D_003A9C20[];
extern char D_003F7630[];
extern int D_003FA1C8[];
extern int lib_strstr(int a, char *b);
extern int FUN_00176b68(int a);

void FUN_00160c38(int idx)
{
    int c = D_006C2D60[idx].character;
    int i;
    for (i = 1; D_003A9C20[c].v[i] != 0; i++) {
        if (lib_strstr(D_003A9C20[c].v[i], D_003F7630) != 0)
            D_003FA1C8[idx] = FUN_00176b68(D_003A9C20[c].v[i]);
    }
}
