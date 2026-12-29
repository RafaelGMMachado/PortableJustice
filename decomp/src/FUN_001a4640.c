#include "../include/function_names.h"
asm(".extern D_003F7F78, 4");
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct V3 { f32 x, y, z; };
struct Obj { u8 p0[0x3C]; u8 type; };
struct Ent {
    u32 x0;
    s8 alive;
    u8 p5;
    u16 x6;
    struct Obj *obj;
    u8 pC[0x1C];
    u8 pl[4];
    struct V3 pos;
    u16 idx;
    u8 x3A;
    s8 x3B;
    u8 x3C;
    u8 p3D[3];
    f32 f40;
    f32 f44;
    f32 f48;
    struct Obj *owner;
};
extern struct Ent D_00696A10[];
extern s8 D_006978A0[];
extern char D_003D3708[];
extern char D_003D36C8[];
extern u16 D_003F7F78;
s8 game_is_paused(void);
struct Ent *FUN_001068b8(struct Ent *, struct Obj *, s32, f32, f32, f32, f32, f32);
void list_free_all(void *);
void debug_print(s32, char *, ...);

static inline void v3copy(struct V3 *d, const struct V3 *s) { *d = *s; }

s32 FUN_001a4640(struct Obj *o, struct V3 *pos, f32 f)
{
    struct V3 p = *pos;
    struct V3 *pp = &p;
    s32 free_i, n, i, t, lim;
    struct Ent *e;
    u16 k;

    if (o == 0)
        return -1;
    free_i = -1;
    n = 0;
    t = o->type;
    if (t >= 102)
        t = 0;
    for (i = 0; i < 32; i++) {
        if (D_00696A10[i].alive == 0) {
            free_i = i;
        } else if (D_00696A10[i].obj->type == t) {
            n++;
            if (t != 0) {
                lim = D_006978A0[t];
                if (n >= lim) {
                    debug_print(8, D_003D3708, t, lim);
                    return -1;
                }
            }
        }
    }
    if (free_i == -1) {
        debug_print(8, D_003D36C8, 32);
        return -1;
    }
    e = &D_00696A10[free_i];
    e->x6 = 0;
    FUN_001068b8(e, o, 4, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    list_free_all(D_00696A10[free_i].pl);
    v3copy(&D_00696A10[free_i].pos, pp);
    e->x3A = 0;
    e->x3B = game_is_paused();
    e->x3C = 0;
    D_00696A10[free_i].f40 = f;
    { f32 *q = &D_00696A10[free_i].f44; *q = 360.0f; }
    D_00696A10[free_i].f48 = 840.0f;
    k = D_003F7F78;
    e->idx = k;
    D_00696A10[free_i].owner = o;
    D_003F7F78 = (k + 1) & 0x7F;
    return free_i | (e->idx << 8) | 0x8000;
}
