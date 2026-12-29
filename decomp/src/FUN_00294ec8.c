/* Cria os efeitos de um disparo: a quantidade e o espalhamento dependem do tipo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { s32 p0; s16 ang; } Obj;

extern struct { u32 seed; } D_003F7278;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017b380(s32);
extern char *ActorProjectile_construct_0027bd50(void *, Obj *, V3 *, V3 *, s32, s32);

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void) { return irand() * (1.0f / 65536.0f); }
static inline f32 srnd(void) { return frnd() * 2.0f - 1.0f; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

/* Ponto aleatório dentro da esfera unitária. */
static inline V3 rnd_sphere(void)
{
    V3 r;

    v3_set(&r, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(&r, srnd(), srnd(), srnd());
    } while (r.x * r.x + r.y * r.y + r.z * r.z > 1.0f);
    return r;
}

char *FUN_00294ec8(void *self, Obj *obj, V3 *pos, V3 *dir, s32 type, s32 extra)
{
    V3 vel;
    V3 tmp;
    char *ret;

    /* O construtor recebe cópias dos vetores (parâmetros por valor no C++). */
    switch (type) {
    case 8: {
        s32 i;

        for (i = 0; i < 5; i++) {
            f32 cs, sn;

            tmp = rnd_sphere();
            v3_mul(&vel, &tmp, 0.1f);
            cs = FUN_00142c98(obj->ang);
            sn = FUN_00142d50(obj->ang);
            v3_set(&tmp, cs, sn, 0.0f);
            v3_add(&vel, &tmp);
            {
                void *mem = FUN_0017b380(0xD0);
                V3 pad; /* sem uso: a cópia de pos fica em sp+0x30 */
                V3 p;

                p = *pos;
                ret = ActorProjectile_construct_0027bd50(mem, obj, &p, &vel, type, extra) + 0xD0;
            }
        }
        break;
    }
    case 11: {
        s32 i;

        for (i = 0; i < 15; i++) {
            void *mem;

            tmp = rnd_sphere();
            v3_set(&vel, tmp.x * 0.3f + dir->x, tmp.y * 0.3f + dir->y, tmp.z * 0.3f + dir->z);
            mem = FUN_0017b380(0xD0);
            tmp = *pos;
            ret = ActorProjectile_construct_0027bd50(mem, obj, &tmp, &vel, type, extra) + 0xD0;
        }
        break;
    }
    case 24: {
        s32 i;

        for (i = 0; i < 10; i++) {
            void *mem;

            tmp = rnd_sphere();
            v3_set(&vel, tmp.x * 0.3f + dir->x, tmp.y * 0.3f + dir->y, tmp.z * 0.3f + dir->z);
            mem = FUN_0017b380(0xD0);
            tmp = *pos;
            ActorProjectile_construct_0027bd50(mem, obj, &tmp, &vel, type, extra);
        }
        /* sem break no jogo: segue para o caso padrão */
    }
    default: {
        void *mem = FUN_0017b380(0xD0);

        vel = *pos;
        tmp = *dir;
        ret = ActorProjectile_construct_0027bd50(mem, obj, &vel, &tmp, type, extra);
        break;
    }
    }
    return ret;
}
