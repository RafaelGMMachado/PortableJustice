#include "../include/function_names.h"
extern int lib_strcmp(void *, void *);
extern void debug_print(int, void *, void *);
extern char D_003D0348[];

struct Tab { unsigned short count; char pad[2]; char ent[1]; };

char *lump_find_entry(struct Tab *t, void *name, int report)
{
    int lo, hi, mid, c;
    char *base;
    if (t == 0)
        return 0;
    base = t->ent;
    lo = 0;
    hi = t->count - 1;
    {
        int last = hi;
        for (;;) {
            mid = (lo + hi) >> 1;
            if (mid < 0) {
                c = 1;
            } else if (last < mid) {
                c = -1;
            } else {
                c = lib_strcmp(name, *(void **)(base + mid * 0xC));
            }
            if (c == 0)
                return base + mid * 0xC;
            if (lo >= hi) {
                if (report)
                    debug_print(2, D_003D0348, name);
                return 0;
            }
            if (c > 0)
                lo = mid + 1;
            else
                hi = mid - 1;
        }
    }
}
