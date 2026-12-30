#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* Busca de entidades numa caixa em volta de `pos` (raio `r`), filtradas por flags, por um cone de visão
 * (`fov`, em graus, -1 = sem cone), por uma faixa lateral (`dist`, 0 = sem faixa), por "estar à frente"
 * (`front`) e por um filtro virtual; as aprovadas entram em `list`, ordenadas pela distância no plano XY
 * se `sort`. Ângulos de 16 bits (0x10000 = volta inteira). */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

struct VE { s16 d; s16 i; void *f; };

struct Node {
    struct Node *next;  /* 0x00 */
    struct Node *prev;  /* 0x04 */
    char p8[4];
    void *obj;          /* 0x0C */
};

struct List { struct Node *head; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALL1(T, o, off, x) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d, x); })

typedef V3 *(*PFV3)(void *);
typedef s32 (*PFI1)(void *, void *);

extern s64 actor_get_flags(void *);
extern void FUN_00182890(V3 *, V3 *, void **, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00142df8(V3 *, V2 *, V3 *);
extern void FUN_00174c58(struct List *, struct Node *, void *);
extern f32 fabsf(f32);

/* Direção (seno, cosseno) de um ângulo de 16 bits. */
static inline void dir(V2 *v, s16 a)
{
    v->x = FUN_00142c98(a);
    v->y = FUN_00142d50(a);
}

static inline void dir32(V2 *v, s32 a)
{
    v->x = FUN_00142c98(a);
    v->y = FUN_00142d50(a);
}

static inline s32 rnd(f32 x)
{
    return (s32)(x >= 0.0f ? x + 0.5f : x - 0.5f);
}

void FUN_00322348(V3 *pos, f32 r, s16 ang, f32 fov, f32 dist, TargetMask mask, struct List *list,
                  void *filt, s32 sort, s32 front, s32 flag)
{
    V3 p;
    V3 lo, hi;
    V2 d0, d1, d2, d3;
    void *arr[512];
    V3 op, np;
    s32 i;
    s16 a;
    V3 *pp;
    struct Node *n;
    struct Node *at;
    f32 dd;

    p = *pos;
    pp = &p;
    lo.x = p.x - r; lo.y = p.y - r; lo.z = p.z - r;
    hi.x = p.x + r; hi.y = p.y + r; hi.z = p.z + r;
    d0.x = 0; d0.y = 0;
    d1.x = 0; d1.y = 0;
    d2.x = 0; d2.y = 0;
    d3.x = 0; d3.y = 0;
    FUN_00182890(&lo, &hi, arr, 512);
    dir(&d0, ang);
    if (fov != -1.0f) {
        /* bordas do cone: ang -/+ fov/2, giradas de um quarto de volta */
        a = ang + rnd(fov * 0.5f * 182.04445f) - 0x4000;
        dir(&d1, a);
        a = ang - rnd(fov * 0.5f * 182.04445f) + 0x4000;
        dir(&d2, a);
    }
    if (dist != 0.0f) {
        dir32(&d3, ang + 0x4000);
        /* Duas insns vazias (não geram código): no original o comprimento de vida dos argumentos
         * sort/front/flag era 2 insns maior, o que decide no global-alloc qual deles vai para a pilha
         * (front). A forma C++ que gerava essas insns não foi achada. */
        asm("");
        asm("");
    }

    for (i = 0; arr[i] != 0; i++) {
        void *o;

        if (mask != 0 && !(mask & actor_get_flags(arr[i])))
            continue;
        if (actor_get_flags(arr[i]) & (flag ? 0x20000 : 0x820000))
            continue;
        o = arr[i];
        if (filt != 0 && !VCALL1(PFI1, filt, 0x158, o))
            continue;
        op = *VCALL(PFV3, o, 0x8);
        if (fov != -1.0f) {
            if (FUN_00142df8(pp, &d1, &op) < 0.0f)
                continue;
            if (FUN_00142df8(pp, &d2, &op) < 0.0f)
                continue;
        }
        if (dist != 0.0f) {
            dd = fabsf(FUN_00142df8(pp, &d3, &op));
            if (dist < dd)
                continue;
        }
        if (front != 0 && FUN_00142df8(pp, &d0, &op) <= 0.0f)
            continue;
        if (sort) {
            /* insere antes do primeiro nó mais distante (ou no fim) */
            dd = (pp->x - op.x) * (pp->x - op.x) + (pp->y - op.y) * (pp->y - op.y);
            n = list->head;
            if (n) {
            again:
                np = *VCALL(PFV3, n->obj, 0x8);
                if (!(dd <= (pp->x - np.x) * (pp->x - np.x) + (pp->y - np.y) * (pp->y - np.y))) {
                    struct Node *nx = n->next;
                    at = n;
                    if (nx) {
                        n = nx;
                        goto again;
                    }
                } else {
                    at = n->prev;
                }
                goto ins;
            }
            FUN_00174c58(list, 0, o);
            continue;
        ins:
            FUN_00174c58(list, at, o);
        } else {
            FUN_00174c58(list, 0, o);
        }
    }
}
