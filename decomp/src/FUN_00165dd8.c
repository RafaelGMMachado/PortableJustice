typedef struct { float x, y, z; } V3;

extern void *FUN_0017b380(int size);
extern void FUN_00279340(void *self, V3 *pos, int value, int big);

void FUN_00165dd8(V3 pos, int amount)
{
    int big = 0;
    int i;

    amount /= 13;
    while (amount > 10) {
        amount -= 5;
        big++;
    }
    for (i = 0; i < amount; i++) {
        FUN_00279340(FUN_0017b380(0xD0), &pos, 13, 0);
    }
    for (i = 0; i < big; i++) {
        FUN_00279340(FUN_0017b380(0xD0), &pos, 65, 1);
    }
}
