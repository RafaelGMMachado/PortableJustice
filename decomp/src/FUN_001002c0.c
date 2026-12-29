/* Blocker: construtor com raio, altura e flags lidos das propriedades do mapa.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Blocker {
    const void *vt; /* 0x00 */
    s16 angle;      /* 0x04 */
    f32 radius;     /* 0x08 */
    f32 height;     /* 0x0C */
    char pad10[0x40];
    s64 flags;      /* 0x50 */
    s64 mask;       /* 0x58 */
} Blocker;

extern char D_003B17D8[];
extern char D_003F6D08[];
extern char D_003F6D10[];
extern char D_003C8210[];
extern char D_003C8220[];
extern char D_003C8238[];
extern Blocker *GameObject_construct_00188550(Blocker *, void *, BYREF(V3), void *);
extern s64 actor_get_flags(Blocker *);
extern void FUN_00188fd0(Blocker *, s64);
extern char *FUN_001889d8(Blocker *, const char *, s32);
extern s32 FUN_00188b10(Blocker *, const char *, s32);

Blocker *Blocker_construct(Blocker *self, void *kind, BYREF_PARAM(V3, pos), s16 angle, void *env)
{ BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, kind, BYREF_ARG(pos), env);
    self->vt = D_003B17D8;
    self->angle = angle;
    self->mask = (s64)0xF000 << 21;
    self->radius = 24.0f;
    self->height = 288.0f;
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 22));
    FUN_00188fd0(self, actor_get_flags(self) | 0x200000);
    if (FUN_001889d8(self, D_003F6D08, 0))
        self->radius = FUN_00188b10(self, D_003F6D08, 0);
    if (FUN_001889d8(self, D_003F6D10, 0))
        self->radius = FUN_00188b10(self, D_003F6D10, 0);
    if (self->radius == 0.0f)
        FUN_00188fd0(self, actor_get_flags(self) | 0x20A00);
    if (FUN_00188b10(self, D_003C8210, 0)) {
        FUN_00188fd0(self, actor_get_flags(self) | 0x400);
        self->height = 1.0f;
    }
    if (FUN_00188b10(self, D_003C8220, 0))
        FUN_00188fd0(self, actor_get_flags(self) | 0x4000);
    if (FUN_00188b10(self, D_003C8238, 0)) {
        self->mask &= ~((s64)0x4000 << 20);
        FUN_00188fd0(self, actor_get_flags(self) & ~(s64)0x10000);
    }
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 26));
    return self;
}
