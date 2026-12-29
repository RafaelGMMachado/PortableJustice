typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64_ __attribute__((mode(DI)));

#ifdef __mips__
asm(".extern D_003F7D88, 8");
#endif

struct Node { struct Node *next; struct Node *prev; s32 x8; void *obj; };
struct Iter { struct Node *head; struct Node *cur; s32 x8; s32 xC; s64_ mask; };

extern s64_ D_003F7D88;
extern struct Node *D_003FAF60;
extern struct Node *D_005CE970[120][120];
extern struct Node *D_005DCA70[120][120];
extern struct Iter *FUN_00174ce0(struct Iter *it, struct Node **list, s64_ mask);
extern void FUN_00174dc8(struct Iter *it);
extern void FUN_00174d78(struct Iter *it, s32 flags);

/* Celula a `i` linhas de `c`. No alvo, a ordem da soma precisa ser esta. */
static inline struct Node **at(struct Node **c, s32 i)
{
#ifdef __mips__
    return (struct Node **)(i * 480 + (u32)c);
#else
    return c + i * 120;
#endif
}

static inline void for_each(struct Node **list, void (*fn)(void *))
{
    struct Iter it;
    struct Node *n;
    struct Iter *p = &it;

    FUN_00174ce0(p, list, D_003F7D88);
    while ((n = it.cur) != 0) {
        fn(n->obj);
        FUN_00174dc8(p);
    }
    FUN_00174d78(&it, 2);
}

/* Chama `fn` em todos os objetos da lista global e das duas grades de 120 x 120. */
void FUN_00182700(void (*fn)(void *))
{
    s32 i, j;
    struct Iter it;
    struct Node *n;

    FUN_00174ce0(&it, &D_003FAF60, D_003F7D88);
    while ((n = it.cur) != 0) {
        fn(n->obj);
        FUN_00174dc8(&it);
    }
    FUN_00174d78(&it, 2);
    for (i = 0; i < 120; i++) {
        for (j = 0; j < 120; j++) {
            for_each(at(D_005CE970[0] + j, i), fn);
        }
    }
    /* A segunda grade fica por extenso: com o inline, o compilador do alvo
       reaproveita o endereco do iterador da primeira e o codigo diverge. */
    for (i = 0; i < 120; i++) {
        for (j = 0; j < 120; j++) {
            struct Iter w;
            struct Node *m;

            FUN_00174ce0(&w, at(D_005DCA70[0] + j, i), D_003F7D88);
            while ((m = w.cur) != 0) {
                fn(m->obj);
                FUN_00174dc8(&w);
            }
            FUN_00174d78(&w, 2);
        }
    }
}
