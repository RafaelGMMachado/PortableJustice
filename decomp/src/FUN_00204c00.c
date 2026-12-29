/* Construtor do SpellBatarang: base FUN_0019f2c8, animação do arremesso e o evento do quadro em que o
 * batarang sai da mão. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8B2C, 4");
asm(".extern D_003F8B30, 4");

typedef struct Owner {
    char p000[0x3DC];
    s32 x3DC;               /* 0x3DC */
} Owner;

typedef struct Batarang {
    char p00[0x10];
    Owner *owner;           /* 0x10 */
    char p14[0x18];
    char *vt;               /* 0x2C */
    void *anim;             /* 0x30 */
    s32 event;              /* 0x34 */
} Batarang;

extern char D_003B92A8[];
extern struct { char *s; } D_003F8B2C;
extern struct { char *s; } D_003F8B30;

extern Batarang *Spell_construct(Batarang *, s32, Owner *, void *, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);

Batarang *SpellBatarang_construct(Batarang *self, s32 yaw, void *pos, s32 a3, Owner *owner, void *sheet)
{
    f32 t;

    Spell_construct(self, a3, owner, sheet, 1);
    self->vt = D_003B92A8;
    FUN_001f4ba0(self->owner, D_003F8B30.s, D_003F8B2C.s, 0, 0x806, &self->anim, 0.05f);
    t = 0.36666667f;
    if (self->owner->x3DC)
        t = 0.16666667f;
    self->event = FUN_00108660(self->anim, 3, t);
    return self;
}
