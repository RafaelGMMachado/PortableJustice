typedef int s32;
struct Node { int a, b, c; void *obj; };
struct It { int a; struct Node *cur; int c[6]; };
extern char D_005CE970[];
extern char D_005DCA70[];
extern s32 D_003FAF60;
#ifdef __mips__
extern void FUN_00174ce0(struct It *, void *, s32);
#else
extern void FUN_00174ce0(struct It *, void *, long long);
#endif
extern void FUN_00174dc8(struct It *);
extern void FUN_00174d78(struct It *, int);

static inline void *cell(char *g, s32 x, s32 y) { return (char *)(y * 0x1E0 + (__SIZE_TYPE__)(g + x * 4)); }

static inline void each(void *list, void (*cb)(void *))
{
    struct It it;
    struct Node *n;

    FUN_00174ce0(&it, list, 0);
    for (n = it.cur; n; n = it.cur) {
        cb(n->obj);
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
}

void FUN_001822a0(void (*cb)(void *))
{
    s32 y, x;

    for (y = 0; y < 120; y++)
        for (x = 0; x < 120; x++)
            each(cell(D_005CE970, x, y), cb);
    for (y = 0; y < 120; y++)
        for (x = 0; x < 120; x++)
            each(cell(D_005DCA70, x, y), cb);
    each(&D_003FAF60, cb);
}
