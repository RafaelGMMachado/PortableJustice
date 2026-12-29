/* FUN_0013eec8: cria um efeito (new de 0x38 bytes) e o entrega ao recipiente de self. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95: { delta, indice, funcao }. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 0x006];
    s32 pool;               /* 0x0A8 */
    s8 slot;                /* 0x0AC */
    char p0AD[0x260 - 0x0AD];
    char **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x6F8 - 0x3E0];
    char action[4];         /* 0x6F8 */
} Owner;

/* Parte comum das magias (construtor FUN_0019f2c8). */
#define SPELL_BASE \
    s32 x00; \
    u32 seed;               /* 0x04 */ \
    s32 level;              /* 0x08 */ \
    void *st;               /* 0x0C */ \
    Owner *o;               /* 0x10 */ \
    f32 x14;                /* 0x14 */ \
    s32 mode;               /* 0x18 */ \
    s32 x1C;                /* 0x1C */ \
    s32 x20;                /* 0x20 */ \
    s32 x24;                /* 0x24 */ \
    s32 end;                /* 0x28 */ \
    void *vt                /* 0x2C */

extern void *FUN_0017b380(s32);
#ifdef __mips__
extern void *EffectPlaySound_construct(void *, Owner *, s32, s32, f32, s32, s32, f32, s32);
#else
extern void *EffectPlaySound_construct(void *, Owner *, s32, s32, s32, s32, s32, f32, f32);
#endif

s32 FUN_0013eec8(Owner *self, s32 a, s32 b, f32 x, s32 c, s32 d, f32 y, s32 e)
{
#ifdef __mips__
    void *obj = EffectPlaySound_construct(FUN_0017b380(0x38), self, a, b, x, c, d, y, e);
#else
    void *obj = EffectPlaySound_construct(FUN_0017b380(0x38), self, a, b, c, d, e, x, y);
#endif
    VE *v = &self->vt[42];
    Owner *list = ((Owner *(*)(void *))v->f)((char *)self + v->d);
    VE *w = &list->vt[2];

    ((s32 (*)(void *, void *))w->f)((char *)list + w->d, obj);
    return 1;
}
