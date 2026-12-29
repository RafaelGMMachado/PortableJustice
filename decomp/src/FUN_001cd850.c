#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_001cd850: monta o nome de um recurso conforme o tipo e, se ele existir, aciona no ator. Nomes sao hipoteses. */

typedef struct {
    char pad0[0x260];
    void **res;
} Actor;

extern char D_003D79F0[];
extern char D_003D7A00[];
extern s64 D_003D7A10[];

extern void *lib_memset(void *, s32, u32);
extern u32 FUN_00188c60(Actor *);
extern s32 lib_sprintf(char *, const char *, ...);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_001a43f8(void *, Actor *, f32);

void FUN_001cd850(Actor *self, s32 kind)
{
    char name[32];

    lib_memset(name, 0, sizeof(name));
    switch (kind) {
    case 1:
        lib_sprintf(name, D_003D79F0, FUN_00188c60(self) % 3u + 1);
        break;
    case 2:
        lib_sprintf(name, D_003D7A00, FUN_00188c60(self) % 3u + 1);
        break;
    case 3:
        __builtin_memcpy(name, D_003D7A10, 15);
        break;
    }
    if (name[0]) {
        void *p = lump_get_entry(*self->res, name, 1);

        if (p) {
            FUN_001a43f8(p, self, 1.0f);
        }
    }
}
