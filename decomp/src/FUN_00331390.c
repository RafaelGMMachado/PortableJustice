#include "../include/function_names.h"
#include "../include/common.h"

struct Node {
    char pad[0x6C];
    struct Node *next;
};
struct Entry {
    char *name;
    struct Node *list;
};
struct O {
    char pad0[0x50];
    struct Entry *entries;   /* 0x50 */
    u16 count;               /* 0x54 */
    u16 u56;
    u16 u58;
    u16 u5A;
    int u5C;
    int state;               /* 0x60 */
    int pad64;
    s64 u68;
    int pad70[2];
    int time;                /* 0x78 */
    int u7C;
    int pad80;
    int u84;
    int u88;
    int u8C;
    int pad90;
    void *anim;              /* 0x94 */
    char pad98[0x18];
    int uB0;
    int active;              /* 0xB4 */
    char list[4];            /* 0xB8 */
    int uBC;
    char *name;              /* 0xC0 */
    int uC4;
};

extern int lib_strlen(const char *s);
extern char *FUN_0017c7a0(int size);
extern void lib_strcpy(char *d, const char *s);
extern void *FUN_0017c778(int size);
extern struct Node *FUN_00330e78(void *p);
extern void FUN_00330f98(struct Node *d, struct Node *s);
extern int FUN_0031c6a0(void);
extern void *FUN_0033b0d0(void *p);
extern void FUN_0033b0f8(void *d, void *s);
extern void FUN_0033f790(void *p);

void FUN_00331390(struct O *d, struct O *s)
{
    u16 i;

    d->uBC = 0;
    d->count = s->count;
    d->u56 = s->u56;
    for (i = 0; i < d->count; i++) {
        struct Node *n;
        struct Node *prev;

        if (s->entries[i].name) {
            /* offset primeiro: no original o addu do endereço é i*8 + base */
            struct Entry *e = (struct Entry *)((i << 3) + (__PTRDIFF_TYPE__)d->entries);

            e->name = FUN_0017c7a0(lib_strlen(s->entries[i].name) + 1);
            lib_strcpy(d->entries[i].name, s->entries[i].name);
        } else {
            d->entries[i].name = 0;
        }
        prev = 0;
        n = s->entries[i].list;
        d->entries[i].list = 0;
        for (; n; n = n->next) {
            struct Node *c = FUN_00330e78(FUN_0017c778(0x70));

            FUN_00330f98(c, n);
            c->next = 0;
            if (!d->entries[i].list) {
                d->entries[i].list = c;
            } else {
                prev->next = c;
            }
            prev = c;
        }
    }
    d->u58 = 0;
    d->u5A = 0;
    d->u5C = 1;
    d->state = 1;
    d->u68 = 1;
    d->time = FUN_0031c6a0();
    d->u7C = s->u7C;
    d->u84 = s->u84;
    d->u8C = s->u8C;
    d->u88 = 0;
    if (s->anim) {
        d->anim = FUN_0033b0d0(FUN_0017c778(0x1C));
        FUN_0033b0f8(d->anim, s->anim);
    } else {
        d->anim = 0;
    }
    d->uB0 = 0;
    d->active = 1;
    if (s->name && *s->name) {
        d->name = FUN_0017c7a0(lib_strlen(s->name) + 1);
        lib_strcpy(d->name, s->name);
    } else {
        d->name = 0;
    }
    FUN_0033f790(d->list);
    d->uC4 = 0;
}
