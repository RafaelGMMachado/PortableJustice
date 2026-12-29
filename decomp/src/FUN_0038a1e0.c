/* sort_heap(first, last, comp) da STL: tira o maior do topo do heap e o põe no fim, até sobrar um elemento. */
typedef struct {
    int a, b, c;
} Item;

extern void FUN_00389ff8(Item *first, int hole, int len, Item *value, int comp);

static inline void pop_heap(Item *first, Item *last, Item *result, Item *value)
{
    Item t = *value;

    *result = *first;
    FUN_00389ff8(first, 0, last - first, &t, 0);
}

void FUN_0038a1e0(Item *first, Item *last)
{
    Item *p;

    if (last - first > 1) {
        p = last;
        do {
            p--;
            last--;
            pop_heap(first, p, p, p);
        } while (last - first > 1);
    }
}
