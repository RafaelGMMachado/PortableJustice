/* FUN_002b4448: destrutor (g++ 2.95, hipotese): para o efeito, solta o sprite, o membro de +0x118 e a base; libera com o bit 0. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef int s32;

typedef struct Member {
    s32 list;       /* 0x00 */
    s32 list2;      /* 0x04 */
    s32 f8;
    void *fx;       /* 0x0C */
    char *vt;       /* 0x10 */
} Member;

typedef struct Self {
    char *vt;
    u8 p4[0x114];
    Member m;       /* 0x118 */
    u8 spr[4];      /* 0x12C */
} Self;

extern char D_003C0498[];
extern char D_003C04C0[];
extern char D_003C2B08[];
extern s32 FUN_002a0cb0(void *);
extern s32 FUN_002a0df0(void *);
extern void FUN_002a0d08(void *, s32);
extern void SimpleBehavior_destroy(void *, s32);
extern void list_free_all(void *);
extern void Breakable_destroy(void *, s32);
extern void FUN_0017b3b0(void *);

void APCSpawnerCar_destroy(Self *self, s32 flags)
{
    Member *m;
    void *fx;

    self->m.vt = D_003C0498;
    self->vt = D_003C04C0;
    m = &self->m;
    fx = m->fx;
    if (FUN_002a0cb0(fx) != 0) {
        if (FUN_002a0df0(fx) != 0)
            FUN_002a0d08(fx, 0);
    }
    SimpleBehavior_destroy(self->spr, 2);
    m->vt = D_003C2B08;
    list_free_all(&self->m.list2);
    list_free_all(m);
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
