/* Grava o estado do objeto num buffer (nomes, flags, orientacao e velocidade) e devolve o
 * numero de bytes escritos. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z, w; } Quat;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct Obj { struct VEnt *vt; } Obj;
typedef struct {
    struct VEnt *vt;
    u8 pad4[0x54];
    u8 name0[0x10];
    u8 name1[0x40];
    u8 name2[0x5C];
    u8 mtx[0x24];
    f32 vel[3];
} Self;

extern s32 FUN_00184ad0(void *);
extern s32 FUN_00142c60(s64);
extern void FUN_00143a00(Quat *, void *);
extern void FUN_00142bb0(Quat *);

typedef Obj *(*ObjFn)(void *);
typedef s64 (*FlagsFn)(void *);

#define VTHIS(o, i) ((char *)(o) + (o)->vt[i].delta)
#define VCALL(T, o, i) (((T)(o)->vt[i].fn)(VTHIS(o, i)))

#define PUT(T, p, v) (*(*(T **)&(p))++ = (v))

static inline void put_quat(u8 **p, f32 x, f32 y, f32 z, f32 w)
{
    PUT(s8, *p, (s32)x);
    PUT(s8, *p, (s32)y);
    PUT(s8, *p, (s32)z);
    PUT(s16, *p, (s32)w);
}

s32 Prop_v28(Self *self, u8 *buf)
{
    u8 *start;
    s64 flags;

    /* O asm vazio impede o cse de tratar start e buf como iguais e dobrar os incrementos do cursor. */
#ifdef __mips__
    __asm__("" : "=r"(start) : "0"(buf));
#else
    start = buf;
#endif
    PUT(s32, buf, FUN_00184ad0(self->name0));
    PUT(s32, buf, FUN_00184ad0(self->name1));
    PUT(s32, buf, FUN_00184ad0(self->name2));
    {
        Obj *o = VCALL(ObjFn, self, 39);

        flags = VCALL(FlagsFn, o, 6);
    }
    if (((s64)1 << FUN_00142c60(flags)) == flags) {
        PUT(s8, buf, FUN_00142c60(flags));
    } else {
        PUT(s32, buf, -1);
        PUT(s64, buf, flags);
        PUT(s8, buf, 0);
    }
    {
        Quat q;

        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 0.0f;

        FUN_00143a00(&q, self->mtx);
        FUN_00142bb0(&q);
        put_quat(&buf, q.x * 127.0f, q.y * 127.0f, q.z * 127.0f, q.w * 10000.0f);
    }
    PUT(s16, buf, (s32)self->vel[0]);
    PUT(s16, buf, (s32)self->vel[1]);
    PUT(s16, buf, (s32)self->vel[2]);
    return buf - start;
}
