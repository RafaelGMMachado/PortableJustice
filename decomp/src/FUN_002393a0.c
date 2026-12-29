/* FUN_002393a0: se o objeto terminou a espera, inicia a animacao (nome pelo modo), avisa o
   componente, toca o som e volta ao estado 3; senao atualiza o bloco em +0x40. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* componente devolvido pelo slot 42 do objeto */
typedef struct VBusca {
    s16 d; s16 i;
    void *(*f)(void *, void *);
} VBusca;
typedef struct CompVt {
    char p00[0x20];
    VBusca busca; /* +0x20 */
} CompVt;
typedef struct Comp { CompVt *vt; } Comp;

typedef struct ObjVt {
    char p00[0x150];
    s16 d150; s16 i150;
    Comp *(*f154)(void *);
} ObjVt;

typedef struct Obj {
    ObjVt *vt;
    char p004[0x260 - 4];
    void **mgr;
    char p264[0x6F8 - 0x264];
    char f6F8[4];
} Obj;

typedef struct Self {
    char p00[0x10];
    Obj *obj;
    char p14[0x18 - 0x14];
    s32 f18;
    char p1C[0x30 - 0x1C];
    s32 f30;
    s32 f34;
    char p38[0x40 - 0x38];
    s32 f40;
    char p44[0x180 - 0x44];
    void *f180;
    s32 f184;
} Self;

asm(".extern D_003F8F60, 4");
asm(".extern D_003F8F6C, 4");
asm(".extern D_003F8F80, 4");

extern s32 D_003F736C;
extern char *D_003F8F60;
extern char *D_003F8F6C;
extern char *D_003F8F80;

extern u8 FUN_001d2628(void *);
extern s32 FUN_001f4ba0(Obj *, char *, char *, s32, s32, void **, f32);
extern void *EffectFootShuffle_type(void);
extern void FUN_00137490(void *);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Obj *, f32);
extern void FUN_001a4038(s32);
extern void FUN_001f7ed0(void *);

static inline Comp *obj_comp(Obj *o)
{
    return o->vt->f154((char *)o + o->vt->d150);
}

/* this ajustado e entrada da vtable calculados antes do argumento (chamada virtual do g++) */
static inline void *comp_busca(Comp *c)
{
    VBusca *e = &c->vt->busca;
    return e->f((char *)c + e->d, EffectFootShuffle_type());
}

static inline char *nome_por_modo(s32 modo)
{
    return modo == 1 ? D_003F8F60 : D_003F8F6C;
}

/* o objeto entra como parametro a parte: assim o a0 e carregado antes da escolha dos nomes */
static inline s32 inicia_anim(Self *s, Obj *o)
{
    return FUN_001f4ba0(o, nome_por_modo(s->f40), nome_por_modo(s->f40), 1, 0x802, &s->f180, 0.02f);
}

void FUN_002393a0(Self *self)
{
    if (FUN_001d2628(self->obj->f6F8)) {
        s32 dur = inicia_anim(self, self->obj);
        self->f34 = D_003F736C + dur / 2;
        {
            void *res = comp_busca(obj_comp(self->obj));
            if (res)
                FUN_00137490(res);
        }
        FUN_001a43f8(lump_get_entry(*self->obj->mgr, D_003F8F80, 1), self->obj, 1.0f);
        FUN_001a4038(self->f184);
        self->f184 = -1;
        self->f18 = 3;
        self->f30 = 2;
    } else {
        FUN_001f7ed0(&self->f40);
    }
}
