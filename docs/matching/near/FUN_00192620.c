typedef struct T { char pad[0x38]; int *tab; } T;
extern T *D_003F7368;
extern int D_003FAA60;

int FUN_00192620(int idx, unsigned short mask, int other)
{
    int e = D_003F7368->tab[idx];
    if ((D_003FAA60 & 0x400) || (e & 0xFF) || idx == other) {
        if (e & 0xFF000000) {
            if (idx != other) return 1;
        } else {
            int v = (e >> 16) & 0xFF;
            if (idx != other && (v & ~mask)) return 1;
        }
        return 0;
    }
    return 1;
}
