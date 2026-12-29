/* FUN_00244878 (SpellRapidFire): quando a acao anterior termina, consulta o componente do ator e passa ao
   estado 2. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VBusca { s16 d; s16 i; void *(*f)(void *, void *); } VBusca;
typedef struct CompVt { char p00[0x20]; VBusca busca; } CompVt;
typedef struct Comp { CompVt *vt; } Comp;
typedef struct ObjVt { char p00[0x150]; s16 d150; s16 i150; Comp *(*f154)(void *); } ObjVt;
typedef struct Actor { ObjVt *vt; char p004[0x6F4]; char action[4]; } Actor;

typedef struct Spell {
    char p00[0x10];
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x14];
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
} Spell;

extern s32 D_003F736C;
extern s32 FUN_001d2628(void *);
extern void *EffectFootShuffle_type(void);
extern void FUN_00137490(void *);

static inline Comp *obj_comp(Actor *o) { return o->vt->f154((char *)o + o->vt->d150); }
static inline void *comp_busca(Comp *c)
{
    VBusca *e = &c->vt->busca;
    return e->f((char *)c + e->d, EffectFootShuffle_type());
}

void FUN_00244878(Spell *self)
{
    if (FUN_001d2628(self->o->action)) {
        void *res = comp_busca(obj_comp(self->o));
        if (res)
            FUN_00137490(res);
        self->f18 = 8;
        self->tEnd = D_003F736C;
        self->state = 2;
    }
}
