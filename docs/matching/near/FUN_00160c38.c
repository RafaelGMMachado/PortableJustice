struct PlayerSlot { int character; char pad[0xB4]; };
struct Row { int w; int items[5]; };
extern struct PlayerSlot D_006C2D60[];
extern struct Row D_003A9C20[];
extern char D_003F7630[];
extern int D_003FA1C8[];
extern int FUN_00378eb8(int a, char *b);
extern int FUN_00176b68(int a);

void FUN_00160c38(int idx)
{
    int c = D_006C2D60[idx].character;
    int i = 1;
    int off;
    int *p;
    if (D_003A9C20[c].items[0] != 0) {
        do {
            off = c * 0x18;
            p = (int *)((char *)D_003A9C20 + off + i * 4);
            if (FUN_00378eb8(*p, D_003F7630) != 0)
                D_003FA1C8[idx] = FUN_00176b68(*p);
            i++;
        } while (*(int *)((char *)D_003A9C20 + i * 4 + off) != 0);
    }
}
