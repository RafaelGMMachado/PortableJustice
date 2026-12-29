extern unsigned char D_003F5A81[];

static inline int low(int c)
{
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

int FUN_00183e20(const signed char *name, int n)
{
    int hash = 0;

    if (n > 0) {
        const signed char *p = name;
        do {
            hash += low(*p++);
            hash += hash << 10;
            hash ^= hash >> 6;
        } while (--n);
    }
    hash += hash << 3;
    hash ^= hash >> 11;
    return hash & 0x1FF;
}
