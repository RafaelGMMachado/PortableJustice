/* FUN_001bb878: percorre a arvore do cenario (nos com dois cortes por eixo) com uma pilha de caixas, descarta o que
 * esta fora da camera e desenha (ou so pede as texturas de) cada objeto das folhas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8534, 1");
asm(".extern D_003F8535, 1");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Box { f32 a[3][2]; } Box;        /* [eixo][min, max] */

typedef struct Pool {
    s32 f0;
    s8 count;           /* 0x04 */
    s8 max;
    u16 flags;
    void *def;          /* 0x08 */
    char pC[0x24];
} Pool;                 /* 0x30 */

typedef struct Tex {
    char p0[8];
    u16 flags;          /* 0x08 */
    char pA[0xA];
    s32 f14;            /* 0x14 */
} Tex;

typedef struct Obj {
    s32 addr;           /* 0x00 */
    s32 qwc;            /* 0x04 */
    V3 lo;              /* 0x08 */
    V3 hi;              /* 0x14 */
    s32 tex;            /* 0x20 */
    u32 flags;          /* 0x24 */
    s32 v28, v2C, v30;  /* 0x28 */
    s16 id, c, s;       /* 0x34 */
    s16 p3A;
} Obj;                  /* 0x3C */

typedef struct Map {
    s32 f0;
    s16 *nodes;         /* 0x04 */
    char p8[0x1C];
    Obj *objs;          /* 0x24 */
} Map;

typedef struct Ent {
    s16 *node;          /* 0x00 */
    s32 mask;           /* 0x04 */
    Box box;            /* 0x08 */
} Ent;                  /* 0x20 */

extern Pool D_006BF160[];
extern s8 D_006A6800[];
extern char *D_006B0440[];
extern s8 D_003F7D24;
extern s8 D_003F8534;
extern s8 D_003F8535;
extern s32 D_003F7318;
extern u8 *D_003FAA64;
extern u8 *D_003FAA68;

extern s32 game_is_paused(void);
extern void anim_advance(Pool *, f32, V3 *, s32, s32);
extern s32 FUN_001b84e8(Box *, s32);
extern s32 FUN_001b8628(Box *, s32);
extern void FUN_001b34b0(Tex *, s32);
extern void FUN_001ba550(Map *, Obj *, s32);

static inline s32 rd32(s16 *p) { return p[0] | p[1] << 16; }

static inline Box obj_box(Obj *o)
{
    Box b;

    b.a[0][0] = o->lo.x;
    b.a[0][1] = o->hi.x;
    b.a[1][0] = o->lo.y;
    b.a[1][1] = o->hi.y;
    b.a[2][0] = o->lo.z;
    b.a[2][1] = o->hi.z;
    return b;
}

static inline void copy(Ent *d, Ent *s) { *d = *s; }

void FUN_001bb878(Map *self)
{
    V3 gap;
    V3 zero;
    Pool *pool;
    Ent stack[16];
    Box b;
    s32 i, n;

    D_003F8535 = 1;
    if (!self)
        return;
    if (!game_is_paused()) {
        for (i = 0; i < 64 && (pool = &D_006BF160[i])->count; i++) {
            zero.x = 0;
            zero.y = 0;
            zero.z = 0;
            anim_advance(pool, 1.0f, &zero, 0, 0);
        }
    }
    stack[0].node = self->nodes;
    stack[0].mask = 0x8000;
    stack[0].box.a[0][0] = -1000000.0f;
    stack[0].box.a[0][1] = 1000000.0f;
    stack[0].box.a[1][0] = -1000000.0f;
    stack[0].box.a[1][1] = 1000000.0f;
    stack[0].box.a[2][0] = -60.0f;
    stack[0].box.a[2][1] = 780.0f;
    n = 1;
    while (n > 0) {
        Ent *e;
        s16 *p;
        s32 v;

        n--;
        e = &stack[n];
        p = e->node;
        v = *p;
        if (v & 0x8000) {
            s32 axis = (u16)*p++ & 0xFFF;
            s32 hi, lo, mask;

            hi = rd32(p);
            p += 2;
            lo = rd32(p);
            p += 2;
            mask = stack[n].mask;
            if (mask == 0x803F) {
                p += 4;
                n++;
                e->node = p + 1;
                stack[n].mask = mask;
                stack[n].node = p + *p;
                n++;
            } else {
                f32 fhi, old_hi, old_lo;
                s32 m1, m2;

                stack[n].box.a[2][0] = (f32)(rd32(p) << 2);
                p += 2;
                stack[n].box.a[2][1] = (f32)(rd32(p) << 2);
                p += 2;
                old_hi = stack[n].box.a[axis][1];
                fhi = (f32)(hi << 2);
                stack[n].box.a[axis][1] = fhi;
                m1 = FUN_001b84e8(&e->box, mask);
                stack[n].box.a[axis][1] = old_hi;
                old_lo = stack[n].box.a[axis][0];
                stack[n].box.a[axis][0] = (f32)(lo << 2);
                m2 = FUN_001b84e8(&e->box, mask);
                if (m1) {
                    if (m2) {
                        copy(&stack[n + 1], &stack[n]);
                        stack[n].box.a[axis][0] = old_lo;
                        stack[n].box.a[axis][1] = fhi;
                        stack[n].mask = m1;
                        e->node = p + 1;
                        n++;
                        stack[n].mask = m2;
                        stack[n].node = p + *p;
                        n++;
                    } else {
                        stack[n].box.a[axis][0] = old_lo;
                        stack[n].box.a[axis][1] = fhi;
                        stack[n].mask = m1;
                        e->node = p + 1;
                        n++;
                    }
                } else if (m2) {
                    stack[n].mask = m2;
                    e->node = p + *p;
                    n++;
                }
            }
        } else {
            s32 mask = stack[n].mask;
            s32 k;

            p++;
            for (k = v; k; k--) {
                Obj *o = &self->objs[(u16)*p++];
                s32 part = 0;

                if (mask != 0x803F) {
                    s32 m;

                    b = obj_box(o);
                    m = FUN_001b84e8(&b, mask);
                    if (!m)
                        continue;
                    part = FUN_001b8628(&b, m) != 0x803F;
                }
                if (!D_003F8534) {
                    if (!(o->flags & 0xC880) && o->id) {
                        s32 t = D_006A6800[o->id];

                        if (t == -1) {
                            D_003F8535 = 0;
                        } else {
                            Tex *tex = (Tex *)(D_006B0440[t] + o->tex);

                            if (tex && (tex->flags & 0x100) && !tex->f14) {
                                D_003F8535 = 0;
                                FUN_001b34b0(tex, o->id);
                            }
                        }
                    }
                } else {
                    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 0xBB8)
                        return;
                    FUN_001ba550(self, o, part);
                }
            }
        }
    }
    D_003F7D24 = 0;
}
