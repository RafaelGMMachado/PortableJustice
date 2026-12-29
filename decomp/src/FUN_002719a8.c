/* FUN_002719a8: dispara o projétil guardado no slot `idx` a partir do ator, com desvio aleatório.
 * Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Self {
    VE *vt;                 /* 0x000 */
    char p4[0x114];
    Mat mtx;                /* 0x118 */
    char p148[0x204 - 0x148];
    s32 f204;               /* 0x204 */
    s32 f208;               /* 0x208 */
    s32 slot[4];            /* 0x20C */
    u8 loaded;              /* 0x21C */
} Self;

typedef struct Shot {
    char p0[0xF4];
    f32 vx;                 /* 0x0F4 */
    f32 vy;                 /* 0x0F8 */
    char pFC[0x188 - 0xFC];
    f32 f188;               /* 0x188 */
} Shot;

typedef Obj *(*ObjFn)(void *);
typedef void *(*PtrFn)(void *);
typedef V3 *(*PosFn)(void *);
typedef f32 (*FloatFn)(void *);

extern u32 D_003F7280;

extern void *lib_memset(void *, s32, s32);
extern void FUN_0017df58(void *, s32, s32, Mat *, f32);
extern void FUN_00141f40(Mat *, Mat *, V3 *);
extern void FUN_00141bf0(Mat *, s32, s32);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_00142640(V3 *, Mat *, V3 *);
extern void *FUN_0017b380(s32);
extern Shot *PhProp_construct_0029e5e0(void *, V3 *, f32, Mat *, s32, s32, s32, s32);
extern void FUN_0029e7b0(Shot *, s32);

#define CALL(t, o, n) ((t)(o)->vt[n].f)((char *)(o) + (o)->vt[n].d)

static inline f32 frand(u32 *seed)
{
    *seed = *seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(*seed >> 16) * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void mat_clear(Mat *m)
{
    lib_memset(m, 0, sizeof(Mat));
}

void FUN_002719a8(Self *self, s32 idx, s32 strong)
{
    s32 off = idx << 2;
    s32 *arr = self->slot;
    s32 *slot = (s32 *)(off + (char *)arr);

    if (*slot) {
        f32 speed = 150.0f;
        Mat bone;
        Mat world;
        Mat rot;
        V3 origin;
        V3 tmp;
        Shot *shot;
        Mat *own;
        Mat *pr;

        mat_clear(&bone);
        mat_clear(&world);
        mat_clear(&rot);
        v3_set(&origin, 0.0f, 0.0f, 0.0f);
        if (strong)
            speed = 550.0f;
        own = &self->mtx;
        {
            Obj *mgr = CALL(ObjFn, self, 39);

            FUN_0017df58(CALL(PtrFn, mgr, 2), 0, idx, &bone, 1.0f);
        }
        pr = &rot;
        tmp = *CALL(PosFn, self, 1);
        FUN_00141f40(pr, own, &tmp);
        FUN_00141bf0(pr, 2, 0x4000);
        FUN_00141618(&world, &bone, pr);
        v3_set(&tmp, 0.0f, 0.0f, 0.0f);
        FUN_00142640(&origin, &world, &tmp);
        shot = PhProp_construct_0029e5e0(FUN_0017b380(0x248), &origin, 1.0f, &world, self->f204, self->f208, 1, 0x832E);
        {
            Obj *p = CALL(ObjFn, self, 42);

            shot->f188 = CALL(FloatFn, p, 13);
        }
        shot->vx = -world.m[3] * speed + (frand(&D_003F7280) - 0.5f) * speed * 0.5f;
        shot->vy = -world.m[4] * speed + (frand(&D_003F7280) - 0.5f) * speed * 0.5f;
        FUN_0029e7b0(shot, 0x241);
        *slot = 0;
        self->loaded--;
    }
}
