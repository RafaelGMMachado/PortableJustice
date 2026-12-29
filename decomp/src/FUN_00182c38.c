/* Sorteia uma posicao livre em volta de um centro (ate 50 tentativas). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;
typedef struct VT {
    char p0[8];
    s16 d8, i8;
    V3 *(*pos)(void *);     /* 0x0C */
    char p10[0x18];
    s16 d28, i28;
    f32 (*rad)(void *);     /* 0x2C */
} VT;
typedef struct Obj { VT *vt; } Obj;

extern u32 D_003F727C;
extern s32 D_003F7368, D_003FAA60;
extern s8 D_003F758D;
extern f32 D_003FAC58;

#ifdef __mips__ /* a ordem antiga é a que dá o escalonamento original; os registradores são os mesmos */
extern f32 FUN_001b6210(s32, V3 *, f32, s32);
#define GRID(m) FUN_001b6210(D_003F7368, &p, (f32)r, m)
#else
extern f32 FUN_001b6210(s32, V3 *, s32, f32);
#define GRID(m) FUN_001b6210(D_003F7368, &p, m, (f32)r)
#endif

extern f32 world_ground_height(s32, V3 *, f32);
extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern s64 actor_get_flags(void *);

static inline u32 rnd(void)
{
    D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
    return D_003F727C >> 16;
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * (1.0f / 65536.0f);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline V3 *obj_pos(Obj *o)
{
    return o->vt->pos((char *)o + o->vt->d8);
}

static inline f32 obj_rad(Obj *o)
{
    return o->vt->rad((char *)o + o->vt->d28);
}

V3 FUN_00182c38(BYREF_PARAM(V3, c), s32 dist, s32 r, s8 *ok, s32 force)
{ BYREF_LOCAL(V3, c)
    V3 pos;
    V3 ofs;
    V3 p;
    V3 v;
    Obj *list[128];
    V3 e0;
    V3 hi;
    V3 e1;
    s32 tries;

    pos = c;
    for (tries = 0; tries < 50; tries++) {
        v3_set(&v, 0.0f, 0.0f, 0.0f);
        do {
            f32 x = rndf() * 2.0f - 1.0f;
            f32 y = rndf() * 2.0f - 1.0f;
            f32 z = rndf() * 2.0f - 1.0f;
            v3_set(&v, x, y, z);
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        p = v;
        ofs.z = 0.0f;
        ofs.x = p.x * (f32)dist;
        ofs.y = p.y * (f32)dist;
        v3_add(&p, &ofs, &c);
        if (GRID(1) == 0.0f) {
            f32 z;

            v3_add(&p, &ofs, &c);
            z = world_ground_height(D_003F7368, &p, (f32)r);
            if ((D_003FAA60 & 0x400) ||
                (D_003F758D && (v3_add(&p, &ofs, &c), GRID(8) != 0.0f))) {
                force = 1;
                z = c.z + D_003FAC58;
            }
            if (z - c.z < 6.0f || force) {
                s32 i = 0;
                Obj **q;

                v3_add(&p, &c, &ofs);
                pos = p;
                pos.z = z;
                v3_set(&e0, (f32)r, (f32)r, 100000.0f);
                v3_sub(&p, &pos, &e0);
                v3_set(&e1, (f32)r, (f32)r, 100000.0f);
                v3_add(&hi, &pos, &e1);
                FUN_00182890(&p, &hi, list, 128);
                if (list[0] == 0)
                    break;
                for (i = 0, q = list; *q != 0; q++, i++) {
                    if (!(actor_get_flags(*q) & 0x200)) {
                        f32 dx, dy;

                        p = *obj_pos(*q);
                        dx = p.x - pos.x;
                        dy = p.y - pos.y;
                        if (dx * dx + dy * dy <= (f32)(r * r) + obj_rad(*q) * obj_rad(*q))
                            break;
                    }
                }
                if (list[i] == 0)
                    break;
            }
        }
    }
    if (ok)
        *ok = tries != 50;
    return pos;
}
