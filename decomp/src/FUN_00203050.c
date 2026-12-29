/* FUN_00203050: construtor de SpellStanceOfSteel, derivado de FUN_0019f2c8 (vtable D_003B9178). Inicia a
   animacao, marca o quadro final e toca o efeito; devolve self. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct Obj {
    char p000[0x260];
    void **mgr;
} Obj;

typedef struct StanceOfSteel {
    char p00[8];
    s32 character;      /* +0x08 */
    void *def;          /* +0x0C */
    Obj *obj;           /* +0x10 */
    char p14[0x2C - 0x14];
    void *vt;           /* +0x2C */
    s32 state;          /* +0x30 */
    s32 ev;             /* +0x34 */
    void *anim;         /* +0x38 */
    s32 end;            /* +0x3C */
} StanceOfSteel;

asm(".extern D_003F8B08, 4");

extern char D_003B9178[];
extern char D_003DB710[];
extern char D_003DB730[];
extern s32 D_003F736C;
extern char *D_003F8B08;

extern void Spell_construct(StanceOfSteel *, s32, Obj *, s32, s32);
extern s32 FUN_001f4ba0(Obj *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Obj *, f32);

StanceOfSteel *SpellStanceOfSteel_construct(StanceOfSteel *self, s32 a1, s32 a2, s32 a3, Obj *obj, s32 a5)
{
    void *snd;

    Spell_construct(self, a3, obj, a5, 1);
    self->vt = D_003B9178;
    self->state = 0;
    self->ev = 0;
    self->anim = 0;
    self->end = 0;
    self->end = D_003F736C + FUN_001f4ba0(self->obj, D_003DB710, D_003DB730, 1, 0x802, &self->anim, 0.02f);
    self->ev = FUN_00108660(self->anim, 3, 1.4166666f);
    snd = lump_get_entry(*self->obj->mgr, D_003F8B08, 1);
    if (snd != 0)
        FUN_001a43f8(snd, self->obj, 1.0f);
    return self;
}
