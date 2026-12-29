/* FUN_00238230 (SpellRainingArrows): laco de disparo: repete a animacao, e nos eventos solta a flecha ou
   prepara a proxima. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8F38, 4");
asm(".extern D_003F8F44, 4");

typedef struct Actor {
    char p000[0xA8];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
} Actor;

typedef struct Spell {
    char p000[0x10];
    Actor *o;               /* 0x010 */
    char p014[0x1C];
    s32 state;              /* 0x030 */
    s32 tEnd;               /* 0x034 */
    s32 ev;                 /* 0x038 */
    s32 flags;              /* 0x03C */
    char p040[0x138];
    void *res178;           /* 0x178 */
    void *res17C;           /* 0x17C */
    char bow[0x10];         /* 0x180 */
    void *anim;             /* 0x190 */
} Spell;

extern char D_003DF1B8[], D_003DF1C8[], D_003DF1E0[], D_003DF1F8[];
extern s32 D_003F736C;
extern char *D_003F8F38, *D_003F8F44;

extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern void FUN_0013eec8(Actor *, char *, char *, f32, void *, s32, f32, s32);
extern s32 FUN_00108660(void *, s32, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_002384b8(Spell *);
extern void FUN_002388d0(Spell *);

void FUN_00238230(Spell *self)
{
    if (self->tEnd - 1 < D_003F736C) {
        self->tEnd = D_003F736C + FUN_001f4ba0(self->o, D_003F8F38, D_003F8F38, 1, 0x802, &self->anim, 0.02f);
        FUN_0013eec8(self->o, D_003DF1B8, D_003DF1C8, 2.25f, self->bow, 0, 0.0f, 0);
        self->state = 2;
    }
    if (self->ev && !FUN_00108860(self->o->pool, self->anim, self->ev, 1)) {
        if (self->flags & 1) {
            self->flags &= ~1;
            FUN_002384b8(self);
            self->ev = FUN_00108660(self->anim, 3, 4.0f / 30.0f);
            FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8F44, 1), self->o, 1.0f);
        } else {
            self->flags |= 1;
            if ((self->flags & 0x38) == 0x20) {
                self->res178 = lump_get_entry(*self->o->names, D_003DF1E0, 1);
                self->res17C = lump_get_entry(*self->o->names, D_003DF1F8, 1);
            }
            self->ev = FUN_00108660(self->anim, 3, 9.5f / 30.0f);
        }
    }
    FUN_002388d0(self);
}
