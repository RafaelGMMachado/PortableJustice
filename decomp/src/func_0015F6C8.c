/* Hipotese: cor, posicao e id do indicador de um objeto da tabela D_003FAC8C
 * (herois pela cor do tipo; inimigos marcados em amarelo). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VE { s16 d; s16 pad; V3 *(*fn)(void *); } VE;

typedef struct Obj {
    VE *vt;                 /* 0x000 */
    u16 id;                 /* 0x004 */
    char pad6[0x1CA];
    u64 f1D0;               /* 0x1D0 */
    char pad1D8[0x190];
    s32 f368;               /* 0x368 */
} Obj;

typedef struct Player {
    u32 type;               /* 0x00 */
    char pad4[8];
    f32 life;               /* 0x0C */
    char pad10[0xA8];
} Player;

extern Obj **D_003FAC8C;
extern Player D_006C2D60[];
extern s32 D_003F736C;

extern s64 actor_get_flags(Obj *);

static inline void rgb(u32 *r, u32 *g, u32 *b, u32 cr, u32 cg, u32 cb)
{
    *r = cr;
    *g = cg;
    *b = cb;
}

s32 func_0015F6C8(s32 index, V3 *pos, u16 *id, u32 *r, u32 *g, u32 *b, f32 *scale)
{
    Obj *o;

    *scale = 1.0f;
    o = D_003FAC8C[index];
    if (o == 0)
        return -1;
    if (actor_get_flags(o) & 0x100000) {
        if (D_006C2D60[o->f368].life <= 0.0f && !(D_003F736C & 0x20))
            return 0;
        switch (D_006C2D60[o->f368].type) {
        case 0:
            rgb(r, g, b, 36, 36, 128);
            break;
        case 1:
            rgb(r, g, b, 64, 128, 64);
            break;
        case 2:
            rgb(r, g, b, 64, 64, 64);
            break;
        case 3:
            rgb(r, g, b, 126, 36, 27);
            break;
        case 4:
            rgb(r, g, b, 128, 128, 0);
            break;
        case 6:
            rgb(r, g, b, 0, 0, 0);
            break;
        case 5:
        case 7:
        case 8:
        case 9:
            rgb(r, g, b, 0, 128, 0);
            break;
        case 10:
            rgb(r, g, b, 237, 188, 39);
            break;
        case 11:
            rgb(r, g, b, 237, 188, 39);
            break;
        case 12:
            rgb(r, g, b, 237, 188, 39);
            break;
        case 13:
            rgb(r, g, b, 237, 188, 39);
            break;
        case 14:
            rgb(r, g, b, 237, 188, 39);
            break;
        }
    } else {
        if ((actor_get_flags(o) & 0x80000) && !(actor_get_flags(o) & 0x800000)
            && (o->f1D0 & 0x80000000u))
            rgb(r, g, b, 231, 193, 82);
        else
            return 0;
    }
    *pos = *((V3 *(*)(void *))o->vt[1].fn)((char *)o + o->vt[1].d);
    *id = o->id;
    return 1;
}
