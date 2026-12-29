/* FUN_001ad6f8: efeito de impacto em superficie (particulas + animacoes "hit_%s%d_%d.anm"). */

/* So para o alocador do SN gcc 2.95: da a extra uma referencia a mais no laco (nao gera instrucao),
 * para extra ficar em $s3 e flags em $s5 como no original. */
#include "../include/function_names.h"
#define JLH_KEEP_REG(v) __asm__("" : : "r"(v))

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
extern char D_003D5478[];
extern char D_00573640[];
extern char D_00573698[];

char *FUN_00158368(Vec3 *);
void particle_add(void *, Vec3 *, Vec3 *, f32);
void lib_memset(void *, s32, s32);
void lib_sprintf(char *, char *, ...);
void debug_print(s32, char *, ...);
void FUN_001a4640(void *, Vec3 *, f32);
void FUN_001a43f8(void *, void *, f32);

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
static inline Vec3 scale(Vec3 *v, f32 s) {
    Vec3 r;
    v->x *= s;
    v->y *= s;
    v->z *= s;
    r.x = v->x;
    r.y = v->y;
    r.z = v->z;
    return r;
}
static inline void add(Vec3 *v, Vec3 *o) {
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void addScaled(Vec3 *p, Vec3 *q, f32 s) {
    Vec3 t;
    t.x = q->x * s;
    t.y = q->y * s;
    t.z = q->z * s;
    add(p, &t);
}

void FUN_001ad6f8(Vec3 *pos, s32 a, s32 b, s32 c, s32 d, u32 flags, f32 power) {
    Vec3 p;
    Vec3 v;

    zero(&p);
    zero(&v);

    if (!(flags & 1)) {
        s32 extra = 0;
        f32 count;
        f32 i;

        if (((a == 3 || a == 7) && (c == 3 || c == 7 || c == 4)) ||
            ((c == 3 || c == 7) && (a == 3 || a == 7 || a == 4)))
            extra = 1;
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
            JLH_KEEP_REG(extra);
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
        char name1[32];
        s32 r1;
        char name2[32];
        s32 r2;
        Vec3 tmp;

        *(Str5 *)name1 = D_003D5460[0];
        lib_memset(name1 + 5, 0, 27);
        r1 = 0;
        *(Str5 *)name2 = D_003D5460[0];
        lib_memset(name2 + 5, 0, 27);
        r2 = 0;

        if (D_003A6460[a].n[b])
            lib_sprintf(name1, D_003D5468, D_003A6460[a].name, b,
                         r1 = (s32) (D_003F7280 = D_003F7280 * 0x19660D + 0x3C6EF35F, D_003F7280 >> 16) % D_003A6460[a].n[b]);
        if (D_003A6460[c].n[d])
            lib_sprintf(name2, D_003D5468, D_003A6460[c].name, d,
                         r2 = (s32) (D_003F7280 = D_003F7280 * 0x19660D + 0x3C6EF35F, D_003F7280 >> 16) % D_003A6460[c].n[d]);
        debug_print(8, D_003D5478, name1, name2);

        if (D_003A6460[a].n[b]) {
            void *obj = D_003F8360[D_003A6460[a].first[b] + r1];
            if (pos) {
                tmp = *pos;
                FUN_001a4640(obj, &tmp, 1.0f);
            } else
                FUN_001a43f8(obj, 0, 1.0f);
        }
        if (D_003A6460[c].n[d]) {
            void *obj = D_003F8360[D_003A6460[c].first[d] + r2];
            if (pos) {
                tmp = *pos;
                FUN_001a4640(obj, &tmp, 1.0f);
            } else
                FUN_001a43f8(obj, 0, 1.0f);
        }
    }
}
