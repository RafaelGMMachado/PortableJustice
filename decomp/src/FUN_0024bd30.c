/* FUN_0024bd30: se o personagem tem o poder em nível 2 ou mais, procura em volta dele o primeiro
 * alvo que esteja dentro do alcance do poder e o devolve (0 se não houver). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct Info {
    char p00[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Power {
    char p000[0x300];
    s32 id;                 /* 0x300 */
    char p304[4];
    Info info;              /* 0x308 */
} Power;

typedef struct Actor {
    char *vt;               /* 0x000 */
    char p004[0x368 - 4];
    s32 slot;               /* 0x368 */
} Actor;

typedef struct Target {
    char *vt;
} Target;

typedef struct Node {
    struct Node *next;
    s32 p4, p8;
    Target *o;              /* 0x0C */
} Node;

typedef struct List {
    Node *head;
    s32 p4, p8;
} List;

typedef struct Skill {
    s32 id;
    s32 rank;
} Skill;

typedef struct Team {
    char p00[0x8C];
    Skill skill[5];         /* 0x8C */
    char pB4[4];
} Team;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003F8988[], D_003F8978[];
extern Team D_006C2D60[];

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3, s32, f32, f32, s64, List *, f32, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s32, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern float sqrtf(float);
extern void list_free_all(List *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o)
{
    VE *e = VENT(o, 0x8);

    return ((PFP)e->f)((char *)o + e->d);
}

static inline s32 o_yaw(void *o)
{
    VE *e = VENT(o, 0x18);

    return ((PFI)e->f)((char *)o + e->d);
}

static inline f32 o_rad(void *o)
{
    VE *e = VENT(o, 0x28);

    return ((PFF)e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub3(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 v3_len(V3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline s32 inside(f32 d, f32 r)
{
    return d <= r;
}

/* Nível do poder: o global de teste vale só de 1 a 5. */
static inline s32 level_of(s32 n, s32 l)
{
    return n >= 1 && n <= 5 ? n : l;
}

/* Quantos níveis acima do primeiro o personagem tem no poder (0 se não o tem). */
static inline s32 extra_levels(Power *self, Actor *a)
{
    s32 i;
    s32 r = 0;
    s32 n = D_003F7F60;

    for (i = 0; i < 5; i++) {
        if (D_006C2D60[a->slot].skill[i].id == self->id) {
            r = level_of(n, D_006C2D60[a->slot].skill[i].rank) - 1;
            break;
        }
    }
    return r;
}

static inline f32 power(Info *info, u8 k, char *name)
{
    return FUN_001ac028(0, info->kind, info, name, D_003A9DE8[k]);
}

Target *SkillSGColdBreath_v7(Power *self, Actor *actor)
{
    s32 lv = extra_levels(self, actor);

    if (lv > 0) {
        List list;
        Info *info = &self->info;
        s32 k = (u8)lv;
        f32 h = power(info, k, D_003F8988);
        s64 mask;
        V3 v;
        Node *n;

        list.head = 0;
        mask = ((s64)0xB002 << 22) | 0x200;
        FUN_00181bb8(&mask);
        v = *o_pos(actor);
#ifdef __mips__
        FUN_00322300(v, o_yaw(actor),
                     power(info, k, D_003F8978) * 12.0f,
                     h, ((s64)0x9000 << 21) | 0x400, &list, 0.0f, 0, 1);
#else
        FUN_00322300(BYREF_ARG(v), o_yaw(actor), ((s64)0x9000 << 21) | 0x400, &list, 0, 1, power(info, k, D_003F8978) * 12.0f, h, 0.0f);
#endif
        FUN_00181bd0();
        for (n = list.head; n; n = n->next) {
            Target *t = n->o;
            f32 d;
            f32 r;

            {
                V3 *p = o_pos(t);

                v3_sub3(&v, p, o_pos(actor));
            }
            d = v3_len(&v);
            r = power(info, k, D_003F8978);
            if (inside(d, r * 12.0f + o_rad(t))) {
                list_free_all(&list);
                return t;
            }
        }
        list_free_all(&list);
    }
    return 0;
}
