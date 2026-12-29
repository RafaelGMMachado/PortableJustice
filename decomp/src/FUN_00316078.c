/* FUN_00316078: no estado 0x28, procura objetos numa caixa de 72 em volta e aplica efeito nos que
 * estao a ate 144 no plano XY; no estado 0x64 encerra. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj Obj;

typedef struct VSlot {
    s16 delta;
    s16 pad;
    V3 *(*fn)(void *);
} VSlot;

typedef struct VTable {
    VSlot s0;
    VSlot pos;
} VTable;

struct Obj {
    VTable *vt;             /* 0x00 */
    char pad4[0x498];
    s32 f49C;               /* 0x49C */
    char pad4A0[0x18];
    s32 state;              /* 0x4B8 */
};

extern void FUN_00181bb8(u64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern u64 actor_get_flags(Obj *);
#ifdef __mips__
extern void FUN_00163408(Obj *, Obj *, f32, f32, s32, s32, s32, s32, s32);
#else
extern void FUN_00163408(f32, f32, Obj *, Obj *, s32, s32, s32, s32, s32);
#endif
extern void FUN_00313a08(Obj *);

static inline void v3set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline V3 *vpos(Obj *o)
{
    return o->vt->pos.fn((char *)o + o->vt->pos.delta);
}

void FUN_00316078(Obj *self)
{
    if (self->state == 0x28) {
        u64 mask;
        Obj *list[0x14];
        Obj **p;
        V3 a;
        V3 b;

        mask = (((u64)0x8002 << 20) | 0x80C0) << 2;
        FUN_00181bb8(&mask);
        {
            V3 max;
            V3 ext2;
            V3 *c;
            V3 *mn;

            c = vpos(self);
            v3set(&b, 72.0f, 72.0f, 72.0f);
            mn = &a;
            v3set(&a, c->x - b.x, c->y - b.y, c->z - b.z);
            c = vpos(self);
            v3set(&ext2, 72.0f, 72.0f, 72.0f);
            v3set(&max, c->x + ext2.x, c->y + ext2.y, c->z + ext2.z);
            FUN_00182890(mn, &max, list, 0x14);
        }
        FUN_00181bd0();
        for (p = list; *p != 0; p++) {
            f32 dx;
            f32 dy;

            v3set(&a, 0.0f, 0.0f, 0.0f);
            v3set(&b, 0.0f, 0.0f, 0.0f);
            a = *vpos(self);
            b = *vpos(*p);
            dx = a.x - b.x;
            dy = a.y - b.y;
            if (__builtin_sqrtf(dx * dx + dy * dy) <= 144.0f && *p != self) {
                f32 f = 700.0f;

                if (actor_get_flags(*p) & ((u64)0x8000 << 20)) {
                    f = 75.0f;
                }
#ifdef __mips__
                FUN_00163408(*p, self, f, f, 0x8000000, 0, 0, 0, 0);
#else
                FUN_00163408(f, f, *p, self, 0x8000000, 0, 0, 0, 0);
#endif
            }
        }
    }
    if (self->state == 0x64) {
        FUN_00313a08(self);
        self->f49C = 0;
    }
}
