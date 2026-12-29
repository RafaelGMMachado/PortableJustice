/* FUN_00305b20: cria o recurso conforme a flag da entidade e destroi o argumento. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Ent { u8 p0[0x10]; u32 flags; } Ent;

extern char D_003E9AE0[], D_003E9BA0[], D_003E9BB0[];
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00380f70(Ent *, s32);

void *FUN_00305b20(void *self, Ent *e) {
    void *r;

    if (e->flags & 0x4000000) {
        r = lump_get_entry(D_003E9AE0, D_003E9BA0, 1);
    } else {
        r = lump_get_entry(D_003E9AE0, D_003E9BB0, 1);
    }
    FUN_00380f70(e, 2);
    return r;
}
