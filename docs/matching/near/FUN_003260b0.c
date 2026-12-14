int FUN_003260b0(char *arg0, int *arg1, int wide)
{
    char *d = arg0;
    int n = 0;
    int first = *arg1;
    int *e;
    char *o;
    if (first > 0xFFFFFF) {
        int w = 0;
        int ph = 3;
        for (;;) {
            if (ph == 3) {
                w = *arg1;
                arg1++;
            }
            if (wide) {
                ((int *)d)[n] = (signed char)(w >> (ph * 8));
                n++;
            } else {
                d[n] = (char)(w >> (ph * 8));
                n++;
            }
            if (d[n - 1] == 0)
                break;
            ph = (ph + 3) & 3;
        }
        o = d + n;
    } else if (wide) {
        e = (int *)d;
        if (first) {
            int v = *arg1;
            do {
                n++;
                arg1++;
                *e = v;
                v = *arg1;
                e++;
            } while (v);
        }
        o = d + n;
    } else {
        if (first) {
            do {
                unsigned char c = *arg1;
                arg1++;
                d[n] = c;
                n++;
            } while (*arg1);
        }
        o = d + n;
    }
    *o = 0;
    return 0;
}
