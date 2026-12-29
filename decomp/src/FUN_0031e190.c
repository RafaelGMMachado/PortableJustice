#include "../include/function_names.h"
#include "../include/common.h"

/* Construtor: inicia a base, lê as opções do nível e, na primeira vez, posiciona os dois pontos. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Self {
    VEnt *vt;            /* 0x00 */
    s16 angle;           /* 0x04 */
    char pad06[0x2A];
    void *anim;          /* 0x30 */
} Self;

extern VEnt D_003C7820[];
extern s8 D_003F758C;
extern char D_003F9FB8[];
extern char D_003F9F58[];
extern char D_003F9FC0[];
extern char D_003F9FC8[];
extern char D_003F9FD0[];
extern char D_003EC110[];
extern char D_003EC130[];
extern char D_003EC160[];
extern char D_003EC180[];
extern char D_00575A2A[];
extern char D_00575238[];
extern V3 D_00575158[];
extern s16 D_003FABB8[2];
extern s16 D_003FABBC;
extern s32 D_003FAA60;
extern void *D_003F7368;
extern f32 D_003FAC5C;

extern void GameObject_construct_00188550(Self *, s32, V3 *, char **);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern char *FUN_001889d8(Self *, const char *, s32);
extern s32 FUN_00188b10(Self *, const char *, s32);
extern void debug_print(s32, const char *, ...);
extern s32 lib_strcmp(const char *, const char *);
extern s32 FUN_00185330(void *, const char *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 world_ground_height(void *, V3 *, f32);
extern void GameObject_v2(Self *, V3 *);

static inline V3 *vpos(Self *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vcopy(V3 *d, V3 *s) { *d = *s; }
Self *Player1_construct(Self *self, V3 *src, s16 angle, char **env)
{
    V3 pos;
    V3 p;
    V3 *ref = &pos;
    s32 changed = 0;

    pos = *src;
    GameObject_construct_00188550(self, 0, &pos, env);
    self->angle = angle;
    self->vt = D_003C7820;
    FUN_00188fd0(self, actor_get_flags(self) | 0x200200);
    if (D_003F758C != 3) {
        char *a = FUN_001889d8(self, D_003F9FB8, 0);
        char *b = FUN_001889d8(self, D_003F9F58, 0);

        if (D_003F758C <= 0 || (D_003F758C < 2 && FUN_00188b10(self, D_003F9FC0, 0))) {
            changed = 1;
            D_003F758C = 1;
        }
        if (a != 0) {
            debug_print(1, D_003EC110, a);
            if (lib_strcmp(D_00575A2A, a) == 0) {
                changed = 1;
                debug_print(1, D_003F9FC8);
                D_003F758C = 2;
            }
        }
        if (b != 0) {
            debug_print(1, D_003EC130, b, D_00575238);
            if (lib_strcmp(D_00575238, b) == 0) {
                changed = 1;
                debug_print(1, D_003F9FC8);
                D_003F758C = 3;
            }
        }
        if (changed) {
            s32 i;
            s32 off;
            V3 *pts;

            v3_set(&p, 0.0f, 0.0f, 0.0f);
            { s16 r = (s16)((f32)(FUN_00185330(self->anim, D_003F9FD0, 0) % 360) / 360.0f * 65535.0f); D_003FABBC = -(r + self->angle) + 0x4000; }
            for (i = 0, off = 0x4000; i < 2; i++, off += 0x8000) {
                p.x = vpos(self)->x + FUN_00142c98(self->angle + off) * 24.0f;
                p.y = vpos(self)->y + FUN_00142d50(self->angle + off) * 24.0f;
                p.z = ref->z;
                if (!(D_003FAA60 & 0x400)) {
                    p.z = world_ground_height(D_003F7368, &p, 24.0f);
                }
                pts = D_00575158;
                vcopy(&pts[i], &p);
                D_003FABB8[i] = self->angle;
            }
            debug_print(1, D_003EC160);
            GameObject_v2(self, pts);
            D_003FAC5C = pts[0].z;
        } else {
            debug_print(1, D_003EC180);
        }
    }
    return self;
}
