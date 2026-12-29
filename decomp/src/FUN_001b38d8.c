/* FUN_001b38d8: verifica os requisitos listados num no de dados; copia o texto do primeiro que
 * falta (devolve 0) ou o texto de sucesso (devolve 1). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node Node;
typedef struct VEnt {
    s16 delta;
    s16 index;
    s32 (*fn)(void *, Node *);
} VEnt;
typedef struct Mgr { VEnt *vt; } Mgr;

extern char D_003F84C8[];
extern char D_003D58E8[];
extern char D_003F84D0[];

extern Node *FUN_001889d8(Node *, char *, s32);
extern void *level_script_get(void);
extern Mgr *FUN_00380ef8(void *);
extern u16 *FUN_001aea70(Node *);
extern void FUN_001485d0(u16 *, u16 *);

static inline s32 has(Mgr *m, Node *n) {
    VEnt *e = &m->vt[4];

    return e->fn((char *)m + e->delta, n);
}

static inline void copy(u16 *out, Node *n) {
    FUN_001485d0(out, FUN_001aea70(n));
}

static inline s32 fail(Node *self, u16 *out) {
    Node *n = FUN_001889d8(self, D_003D58E8, 0);

    if (n != 0) {
        copy(out, n);
    } else {
        *out = 0;
    }
    return 0;
}

static inline s32 done(Node *self, u16 *out) {
    char *key = D_003F84D0;

    if (FUN_001889d8(self, key, 0) != 0) {
        copy(out, FUN_001889d8(self, key, 0));
    } else {
        *out = 0;
    }
    return 1;
}

s32 PushTrigger_v32(Node *self, u16 *out) {
    Node *n;
    s32 i = 0;

    for (; (n = FUN_001889d8(self, D_003F84C8, i)) != 0;) {
        Mgr *m = FUN_00380ef8(level_script_get());

        if (!has(m, n)) {
            return fail(self, out);
        }
        i++;
    }
    if (FUN_001889d8(self, D_003F84D0, 0) != 0) {
        FUN_001485d0(out, FUN_001aea70(FUN_001889d8(self, D_003F84D0, 0)));
    } else {
        *out = 0;
    }
    return 1;
}
