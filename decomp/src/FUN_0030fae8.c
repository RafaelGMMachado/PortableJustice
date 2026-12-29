/* FUN_0030fae8: atualizacao por quadro: envia mensagem ao modelo, avanca o estado e cria faiscas
 * nas juntas 8..11. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Msg {
    void *who;              /* 0x00 */
    f32 weight;             /* 0x04 */
    V3 v;                   /* 0x08 */
    s16 h14;
    s32 x18;
} Msg;

typedef struct Obj {
    struct VE *vt;          /* 0x00 */
    char p4[0x90];
    s32 frames;             /* 0x94 */
    s32 state;              /* 0x98 */
    char p9C[0x1C];
    s32 sparks;             /* 0xB8 */
    s32 always;             /* 0xBC */
} Obj;

typedef void *(*GetFn)(void *);
typedef void (*SendFn)(void *, Msg *, f32);

extern void FUN_0030fdf0(Obj *self);
extern void FUN_0030fe78(Obj *self);
extern void FUN_00310298(Obj *self);
extern void FUN_00259790(Obj *self, s32 joint, V3 *a, V3 *b);
extern void particle_add(void *sys, V3 *a, V3 *b, f32 t);
extern char D_006CE110[];
extern u32 D_003F7278;

#define VENT(o, n) (&(*(struct VE **)(o))[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_scale(V3 *r, V3 *a, f32 s) {
    r->x = a->x * s;
    r->y = a->y * s;
    r->z = a->z * s;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static inline u32 rnd(u32 n) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) % n;
}

void boss_HOJGun_v23(Obj *self) {
    Msg msg;
    V3 *mv = &msg.v;
    s32 i;

    msg.who = self;
    msg.weight = 1.0f;
    v3_zero(mv);
    msg.h14 = 0;
    msg.x18 = 0;
    {
        struct VE *e1 = VENT(self, 36);
        void *o1 = ((GetFn)e1->f)(THIS(self, e1));
        struct VE *e2 = VENT(o1, 8);
        void *o2 = ((GetFn)e2->f)(THIS(o1, e2));
        struct VE *e3 = VENT(o2, 2);
        ((SendFn)e3->f)(THIS(o2, e3), &msg, 1.0f);
    }
    self->frames++;
    switch (self->state) {
    case 0:
        FUN_0030fdf0(self);
        break;
    case 1:
        FUN_0030fe78(self);
        break;
    case 2:
        FUN_00310298(self);
        break;
    }
    if (self->sparks) {
        for (i = 8; i < 12; i++) {
            V3 a;
            V3 b;
            V3 c;

            v3_zero(&a);
            v3_zero(&b);
            FUN_00259790(self, i, &a, &b);
            v3_scale(&c, &a, 2.0f);
            v3_sub(&b, &b, &c);
            a.z += 10.0f;
            if (!self->always)
                particle_add(D_006CE110, &a, &b, 0.0f);
            else if ((s32)rnd(100) < 30)
                particle_add(D_006CE110, &a, &b, 0.0f);
        }
    }
}
