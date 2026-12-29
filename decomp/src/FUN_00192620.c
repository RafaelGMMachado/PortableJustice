typedef struct T { char pad[0x38]; int *tab; } T;
extern T *D_003F7368;
extern int D_003FAA60;

int FUN_00192620(int idx, unsigned short mask, int other)
{
    int e = D_003F7368->tab[idx];
    int v;

    if (!(D_003FAA60 & 0x400) && !(e & 0xFF) && idx != other)
        goto yes;
    if (e & 0xFF000000) {
        v = (e >> 16) & 0xFF;
        if (idx == other) goto no;
        asm("" : : "r"(v)); /* mantem o calculo de v neste ramo, como no original */
    yes:
        return 1;
    }
    v = (e >> 16) & 0xFF;
    if (idx != other && (v & ~mask)) return 1;
no:
    return 0;
}
