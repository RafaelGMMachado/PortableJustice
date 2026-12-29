#include "../include/function_names.h"
#include "../include/common.h"

struct M { float v[6]; };
struct C { float v[8]; };
struct Node {
    char pad[0x2C];
    struct Node *next;
};
struct O {
    int u0;
    int u4;
    unsigned short u8;
    s64 u10;
    int u18;
    struct M m;          /* 0x1C */
    struct C c;          /* 0x34 */
    s64 u58;
    unsigned short u60;
    char *name;          /* 0x64 */
    struct Node *list;   /* 0x68 */
};

extern void FUN_003297d0(struct M *d, struct M *s);
extern void FUN_00327dd0(struct C *d, struct C *s);
extern int lib_strlen(const char *s);
extern char *FUN_0017c7a0(int size);
extern void lib_strcpy(char *d, const char *s);
extern void *FUN_0017c778(int size);
extern struct Node *FUN_00326948(void *p);
extern void FUN_00326a30(struct Node *d, struct Node *s);
extern void FUN_00331098(struct O *o, struct Node *n);

void FUN_00330f98(struct O *d, struct O *s)
{
    struct Node *n;

    d->list = 0;
    d->name = 0;
    d->u0 = s->u0;
    d->u10 = s->u10;
    d->u4 = s->u4;
    d->u8 = s->u8;
    d->u18 = s->u18;
    FUN_003297d0(&d->m, &s->m);
    FUN_00327dd0(&d->c, &s->c);
    d->u58 = s->u58;
    d->u60 = s->u60;
    if (s->name) {
        d->name = FUN_0017c7a0(lib_strlen(s->name) + 1);
        lib_strcpy(d->name, s->name);
    }
    for (n = s->list; n; n = n->next) {
        struct Node *c = FUN_00326948(FUN_0017c778(0x30));

        FUN_00326a30(c, n);
        FUN_00331098(d, c);
    }
}
