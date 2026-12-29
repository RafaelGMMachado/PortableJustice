/* FUN_00266490: troca o estado de animacao do objeto, se permitido. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Anim { s32 a; s32 data; } Anim;
typedef struct Self {
    VEnt *vt;
    Obj *out;    /* 0x04 */
    s32 flags;   /* 0x08 */
    s32 state;   /* 0x0C */
} Self;

extern char D_003E2E18[];
extern char D_003E2E28[];
extern char D_003F9430[];

extern Anim *lump_find_entry(void *set, const char *name, s32 warn);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

s32 NoScriptAction_v5(Self *self, void *actor, u32 state) {
    s32 ok = 1;

    switch (self->state) {
    case 0:
        break;
    case 1:
        if (state == 1)
            ok = 0;
        break;
    case 0x12:
        ok = 0;
        break;
    case 0x13:
        ok = 0;
        break;
    default:
        if (self->state == state)
            ok = 0;
        break;
    }

    if (!ok)
        return 0;
    {
        void *set = vcall(vcall(actor, 40), 13);
        Anim *anim;
        s32 flag;

        if (set == 0)
            return 0;
        anim = 0;
        flag = 0;
        switch (state) {
        case 0:
            break;
        case 1:
            flag = 1;
            anim = lump_find_entry(set, D_003E2E18, 1);
            break;
        case 2:
            if (self->flags & 2)
                anim = lump_find_entry(set, D_003F9430, 1);
            else
                anim = lump_find_entry(set, D_003E2E28, 1);
            flag = 1;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            flag = 1;
            anim = lump_find_entry(set, D_003F9430, 1);
            break;
        case 8: {
            VEnt *e = &self->vt[7];
            ((void (*)(void *, void *, s32))e->fn)((char *)self + e->delta, actor, 2);
            break;
        }
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        default:
            ok = 0;
            break;
        }

        if (ok && anim && anim->data) {
            Obj *o = self->out;
            VEnt *e = &o->vt[3];
            ((void (*)(void *, s32, s32, s32))e->fn)((char *)o + e->delta, 0, anim->data, flag);
            self->state = state;
            if (state == 7) {
                VEnt *e2 = &self->vt[6];
                ((void (*)(void *, void *, s32))e2->fn)((char *)self + e2->delta, actor, 2);
            }
        } else {
            self->state = 0;
        }
    }
    return ok;
}
