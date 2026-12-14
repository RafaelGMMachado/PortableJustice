struct O {
    char pad0[0xDC];
    unsigned char n;
    char pad1[3];
    int a[4];
    int b[4];
};
extern void FUN_00325e20(void *, int);

void FUN_0019cd88(struct O *o)
{
    int i = 0;
    int k;

    if (o->n != 0) {
        k = i * 4;
        do {
            if (*(int *)((char *)o + k + 0xF0) != 0)
                FUN_00325e20((char *)o + 8, *(int *)((char *)o + k + 0xE0));
            i++;
            k = i * 4;
        } while (i < o->n);
    }
    o->n = 0;
}
