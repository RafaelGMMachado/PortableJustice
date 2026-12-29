/* FUN_00320d80: construtor derivado de FUN_00188550: le parametros por nome, prepara mascaras e liga flags. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;

typedef struct {
    char *vt;            /* 0x00 */
    char pad004[0x1C];
    char f20[0x38];      /* 0x20 */
    char name[0x20];     /* 0x58 */
    s32 f78;             /* 0x78 */
    s32 f7C;             /* 0x7C */
    s32 f80;             /* 0x80 */
    s32 f84;             /* 0x84 */
    f32 f88;             /* 0x88 */
    f32 f8C;             /* 0x8C */
    char f90[8];         /* 0x90 */
    char f98[8];         /* 0x98 */
    char *fA0;           /* 0xA0 */
} Obj;

extern char D_003C6F80[];
extern char D_003EC730[];
extern char D_003EC740[];
extern char D_003EC758[];
extern char D_003F9F58[];
extern char D_003F9FA8[];
extern char D_003FA088[];
extern s32 D_003FBFA8; /* cabeca de lista; escalar: muda o escalonamento */

extern void GameObject_construct_00188550(Obj *self, void *owner, V3 *pos, s32 a);
extern s32 FUN_00188b10(Obj *self, char *name, s32 i);
extern char *FUN_001889d8(Obj *self, char *name, s32 i);
extern void lib_strcpy(char *dst, char *src);
extern s32 FUN_00184158(char *name);
extern void lib_memset(void *p, s32 v, s32 n);
extern void lump_get(char *name);
extern void FUN_00174bc8(char *list, char *node, Obj *self);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern void FUN_00181ce8(Obj *self);

Obj *Teleporter_construct(Obj *self, BYREF_PARAM(V3, pos), s32 a)
{ BYREF_LOCAL(V3, pos)
    s64 bits;

    GameObject_construct_00188550(self, 0, &pos, a);
    self->vt = D_003C6F80;
    self->f7C = 1;
    self->f80 = 1;
    self->f84 = 0;
    self->f88 = 32.0f;
    self->f8C = 48.0f;
    self->f78 = FUN_00188b10(self, D_003EC730, 0) != 0;
    lib_strcpy(self->name, FUN_001889d8(self, D_003F9F58, 0));
    self->fA0 = FUN_001889d8(self, D_003F9FA8, 0);
    if (self->fA0 == 0) {
        self->fA0 = D_003EC740;
    }
    if (!FUN_00184158(FUN_001889d8(self, D_003FA088, 0))) {
        self->f7C = 0;
    }
    bits = self->f78 ? 0x200000 : 0;
    self->f8C *= self->f8C;
    lib_memset(self->f98, 0, 8);
    lib_memset(self->f90, -1, 8);
    lump_get(D_003EC758);
    FUN_00174bc8((char *)&D_003FBFA8, self->f20, self);
    {
        s64 f = actor_get_flags(self);
        bits |= 0x200;
        FUN_00188fd0(self, f | bits);
    }
    FUN_00181ce8(self);
    return self;
}
