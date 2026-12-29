/* Efeito de impacto num ponto: partículas aleatórias e uma animação "hit_%s%d_%d.anm". */

#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } Vec3;
typedef struct { char *name; s8 n[4]; s16 first[4]; } Entry;
typedef struct { char c[5]; } Str5;

asm(".extern D_003F8360, 4");

extern u32 D_003F7278;
extern u32 D_003F7280;
extern void **D_003F8360;
extern Entry D_003A6460[];
extern Str5 D_003D5460[];              /* "NONE" */
extern char D_003D5468[];
extern char D_00573640[];
extern char D_00573698[];

char *FUN_00158368(Vec3 *);
void particle_add(void *, Vec3 *, Vec3 *, f32);
void lib_memset(void *, s32, s32);
void lib_sprintf(char *, char *, ...);
void FUN_001a4640(void *, Vec3 *, f32);

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 rndSigned(void) {
    return 2.0f * ((f32) (s32) rnd() * 0.000015258789f) - 1.0f;
}
static inline void rndInSphere(Vec3 *v) {
    do {
        v->x = rndSigned();
        v->y = rndSigned();
        v->z = rndSigned();
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}
static inline void zero(Vec3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}
static inline Vec3 rndVec(void) {
    Vec3 r;
    zero(&r);
    do {
        r.x = rndSigned();
        r.y = rndSigned();
        r.z = rndSigned();
    } while (r.x * r.x + r.y * r.y + r.z * r.z > 1.0f);
    return r;
}
static inline void add(Vec3 *v, Vec3 *o) {
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

void FUN_001adf40(Vec3 *pos, s32 a, s32 b, u32 flags, s32 extra, f32 power) {
    Vec3 p;
    Vec3 v;

    zero(&p);
    zero(&v);

    if (!(flags & 1)) {
        f32 count;
        f32 i;

        count = power * power * power * 71.17334f * 0.0001f;
        if (count < 10.0f)
            count = 10.0f;
        for (i = 0.0f; i < count; i += 1.0f) {
            Vec3 t;
            Vec3 q;
            rndInSphere(&p);
            p.x *= power;
            p.y *= power;
            p.z *= power;
            t.x = p.x;
            t.y = p.y;
            t.z = p.z;
            v = t;
            add(&p, pos);
            particle_add(FUN_00158368(&p), &p, &v, 0.0f);
            if (extra) {
                q = rndVec();
                t.x = q.x * 10.0f;
                t.y = q.y * 10.0f;
                t.z = q.z * 10.0f;
                add(&p, &t);
                if ((s32) i & 1)
                    particle_add(D_00573640, &p, &v, 0.0f);
                v.x *= 4.0f;
                v.y *= 4.0f;
                v.z *= 4.0f;
                particle_add(D_00573698, &p, &v, 0.0f);
                particle_add(D_00573698, &p, &v, 0.0f);
                particle_add(D_00573698, &p, &v, 0.0f);
            }
        }
    }

    if (!(flags & 4)) {
        char name[32];
        s32 r;
        Vec3 tmp;

        *(Str5 *)name = D_003D5460[0];
        lib_memset(name + 5, 0, 27);
        r = 0;

        if (D_003A6460[a].n[b]) {
            void *obj;

            lib_sprintf(name, D_003D5468, D_003A6460[a].name, b,
                         r = (s32) (D_003F7280 = D_003F7280 * 0x19660D + 0x3C6EF35F, D_003F7280 >> 16) % D_003A6460[a].n[b]);
            obj = D_003F8360[D_003A6460[a].first[b] + r];
            tmp = *pos;
            FUN_001a4640(obj, &tmp, 1.0f);
        }
    }
}
