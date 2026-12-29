#include "../include/function_names.h"
#include "../include/common.h"

/* Encerra o sistema: solta o handle, zera a tabela e destroi os objetos globais. Nomes sao hipoteses. */
asm(".extern D_003F9A88, 4");
asm(".extern D_003F9A8C, 4");
asm(".extern D_003F9A90, 4");
asm(".extern D_003F9A94, 4");
asm(".extern D_003F9A98, 4");
asm(".extern D_003F9A9C, 4");
asm(".extern D_003F9AA0, 4");
asm(".extern D_003F9AA4, 4");
asm(".extern D_003F9AA8, 4");
asm(".extern D_003F9AB0, 4");
asm(".extern D_003F9AB4, 4");

struct Obj;
typedef struct VEntry {
    s16 d;
    s16 pad;
    void (*f)(void *, s32);
} VEntry;

typedef struct Obj {
    VEntry *vt;
} Obj;

extern Obj *D_003F9A88;
extern Obj *D_003F9A8C;
extern Obj *D_003F9A90;
extern Obj *D_003F9A94;
extern Obj *D_003F9A98;
extern Obj *D_003F9A9C;
extern Obj *D_003F9AA0;
extern Obj *D_003F9AA4;
extern Obj *D_003F9AA8;
extern Obj *D_003F9AB0;
extern Obj *D_003F9AB4;
extern char D_003FBB98[];
extern char D_006CB7D0[];

extern void handle_set(void *, void *);
extern void *lib_memset(void *, s32, s32);

static inline void destroy(Obj *o)
{
    VEntry *e = &o->vt[21];

    e->f((char *)o + e->d, 3);
}

void FUN_002c9e50(void)
{
    handle_set(D_003FBB98, 0);
    lib_memset(D_006CB7D0, 0, 0x20);
    if (D_003F9A88 != 0) {
        destroy(D_003F9A88);
        D_003F9A88 = 0;
    }
    if (D_003F9A90 != 0) {
        destroy(D_003F9A90);
        D_003F9A90 = 0;
    }
    if (D_003F9A94 != 0) {
        destroy(D_003F9A94);
        D_003F9A94 = 0;
    }
    if (D_003F9A98 != 0) {
        destroy(D_003F9A98);
        D_003F9A98 = 0;
    }
    if (D_003F9A9C != 0) {
        destroy(D_003F9A9C);
        D_003F9A9C = 0;
    }
    if (D_003F9AA0 != 0) {
        destroy(D_003F9AA0);
        D_003F9AA0 = 0;
    }
    if (D_003F9AA4 != 0) {
        destroy(D_003F9AA4);
        D_003F9AA4 = 0;
    }
    if (D_003F9A8C != 0) {
        destroy(D_003F9A8C);
        D_003F9A8C = 0;
    }
    if (D_003F9AA8 != 0) {
        destroy(D_003F9AA8);
        D_003F9AA8 = 0;
    }
    if (D_003F9AB0 != 0) {
        destroy(D_003F9AB0);
        D_003F9AB0 = 0;
    }
    if (D_003F9AB4 != 0) {
        destroy(D_003F9AB4);
        D_003F9AB4 = 0;
    }
}
