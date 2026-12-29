/* FUN_00136f60: desenha o modelo preso a cada item da lista. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat33 { f32 m[3][3]; } Mat33;
typedef struct Mat43 { f32 m[4][3]; } Mat43;
struct VE { s16 d; s16 i; void *f; };
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef struct Handle { void *p; } Handle;

typedef struct Item {
    void *f0;               /* 0x00 */
    void *f4;               /* 0x04 */
    Mat33 rot;              /* 0x08 */
    s32 frame;              /* 0x2C */
    f32 f30;                /* 0x30 */
} Item;

typedef struct List {
    s32 f0;
    u32 n;                  /* 0x04 */
} List;

typedef struct Self {
    s32 f0;
    Handle h;               /* 0x04 */
    s32 f8;
    List list;              /* 0x0C */
} Self;

extern void *lib_memset(void *, s32, s32);
extern Item *FUN_00381c68(List *, u32);
extern void *handle_target(Handle *);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, f32 *, Mat33 *, f32);
extern void FUN_00141040(Mat33 *, Mat33 *, Mat33 *);
extern void FUN_00143018(Mat43 *, V3 *, s32);
extern void FUN_001412d8(Mat43 *, Mat33 *, Mat43 *);
extern void FUN_00142168(Mat43 *, f32, f32, f32);
extern void gs_send_registers(void *, void *, s32, V3 *, Mat43 *, s32, s32, s32, s32);

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }

static inline void v3_clear(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void m33_clear(Mat33 *m)
{
    lib_memset(m, 0, sizeof(Mat33));
}

static inline u32 count(List *l)
{
    return l->n;
}

void EffectProjectileRemnant_v1(Self *self)
{
    void *anim;
    u32 i;

    for (i = 0; i < count(&self->list); i++) {
        Mat43 m;
        Item *item;
        Handle *h;
        Mat43 *mp = &m;

        lib_memset(mp, 0, sizeof(m));
        h = &self->h;
        item = FUN_00381c68(&self->list, i);
        anim = vget(vget(handle_target(h), 0x138), 0x10);
        if (anim != 0) {
            V3 zero;
            Mat33 rot;
            V3 pos;
            void *model;

            v3_clear(&zero);
            m33_clear(&rot);
            model = vget(vget(vget(handle_target(h), 0x120), 0x40), 0x58);
            pos = *(V3 *)vget(handle_target(h), 8);
            {
                s32 ang = vint(handle_target(h), 0x18);

                FUN_00180f88(anim, model, &pos, ang, item->frame, &zero, 0, &rot,
                             vflt(handle_target(h), 0x78));
            }
            FUN_00141040(&rot, &rot, &item->rot);
            FUN_00143018(mp, &zero, 0);
            FUN_001412d8(mp, &rot, mp);
            FUN_00142168(mp, 0.0f, item->f30, 0.0f);
            pos = *(V3 *)vget(handle_target(h), 8);
            gs_send_registers(item->f0, item->f4, 1, &pos, mp, 0, -1, 0, 0);
        }
    }
}
