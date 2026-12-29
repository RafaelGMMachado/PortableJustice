/* FUN_003220c8: construtor de um objeto carregado por dois nomes (pasta/arquivo): monta os
 * nomes, completa a extensao e carrega o recurso. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct Obj {
    void *vt;
    char pad4[0x54];
    void *res;
} Obj;

extern char D_003C7260[];
extern char D_003FA0A8[];

extern void GameObject_construct_00188550(Obj *, s32, Vec3 *, void *);
extern void *lib_memset(void *, s32, s32);
extern void lib_strcpy(char *, char *);
extern s32 lib_strstr(char *, char *);
extern void lib_strcat(char *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00181ce8(Obj *);

Obj *SoundEntity_construct(Obj *self, char *dir, char *file, BYREF_PARAM(Vec3, pos)) { BYREF_LOCAL(Vec3, pos)
    char name[0x20];
    char other[0x20];
    char *p;
    char *q;

    GameObject_construct_00188550(self, 0, &pos, 0);
    self->vt = D_003C7260;
    p = name;
    lib_memset(p, 0, 0x20);
    q = other;
    lib_memset(q, 0, 0x20);
    lib_strcpy(p, dir);
    lib_strcpy(q, file);
    if (lib_strstr(p, D_003FA0A8) == 0) {
        lib_strcat(p, D_003FA0A8);
    }
    if (dir != 0 && file != 0) {
        self->res = lump_get_entry(p, q, 1);
    }
    FUN_00181ce8(self);
    return self;
}
