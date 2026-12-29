/* FUN_00224f60: atualiza o SpellProtect: anima a entrada, a sustentacao e a saida do escudo, solta detritos e, com o
   escudo de pe, as faiscas em circulo em volta do dono. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8D08, 4");
asm(".extern D_003F8D0C, 4");
asm(".extern D_003F8D14, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

typedef struct Handle { void *p; } Handle;

/* personagens achados em volta do dono */
typedef struct Node {
    struct Node *next;      /* 0x00 */
    char p04[0xC - 4];
    void *obj;              /* 0x0C */
} Node;

/* SpellProtect (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *obj;             /* 0x10 */
    s32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x2C - 0x1C];
    VE *vt;                 /* 0x2C */
    Node *list;             /* 0x30 */
    s32 phase;              /* 0x34: 0 ativo, 1 fim */
    s32 f38;                /* 0x38 */
    s32 f3C;                /* 0x3C */
    s32 f40;                /* 0x40 */
    s32 f44;                /* 0x44 */
    s32 f48;                /* 0x48 */
    Handle h;               /* 0x4C */
    s32 f50;                /* 0x50 */
    void *res;              /* 0x54 */
} Spell;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

extern struct { u32 seed; } D_003F7278;

static inline u32 girand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 gfrand(void) { return (f32)(s32)girand() * (1.0f / 65536.0f); }

extern s32 lib_fixunssfsi(f32);

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 rsqrtf(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v3_rand(V3 *v)
{
    v->x = 2.0f * gfrand() - 1.0f;
    v->y = 2.0f * gfrand() - 1.0f;
    v->z = 2.0f * gfrand() - 1.0f;
}

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

extern s32 D_003F736C;
extern struct { u32 seed; } D_003F727C;
extern char *D_003F8D08, *D_003F8D0C;
extern struct { s32 n; } D_003F8D14;
extern char D_003DD888[], D_003DD898[], D_003DD8A8[];
extern char D_006C5EB0[], D_006C5F08[], D_006C5F60[];

extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, s32 *, f32);
extern s32 FUN_00108660(s32, s32, f32);
extern s32 FUN_00108860(char *, s32, s32, s32);
extern V3 FUN_001894d0(Owner *, s32);
extern s32 FUN_001c0498(s32);
extern void FUN_001f7940(V3 *, V3 *, f32, char *, char *, s32, char *, s32, u32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern f32 lib_cosf(f32);
extern f32 lib_sinf(f32);
extern void FUN_00225d40(Spell *);

/* a instrucao abs.s; fora do MIPS, o mesmo em C */
static inline f32 absf(f32 x)
{
#ifdef __mips__
    f32 r;

    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
#else
    return x < 0.0f ? -x : x;
#endif
}

static inline void m_48(void *o, s32 on)
{
    VE *e = VENT(o, 0x48);

    ((void (*)(void *, s32))e->f)((char *)o + e->d, on);
}

/* sorteio da segunda semente global */
static inline u32 crand(void)
{
    D_003F727C.seed = D_003F727C.seed * 0x19660D + 0x3C6EF35F;
    return D_003F727C.seed >> 16;
}

void FUN_00224f60(Spell *self)
{
    V3 pos;
    V3 t10;
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    V3 t60;
    V3 t70;
    V3 t80;
    V3 t90;
    V3 tA0;

    if (!self->f38) {
        self->f38 = D_003F736C + FUN_001f4ba0(self->obj, D_003F8D0C, D_003F8D08, 1, 0x802, &self->f50, 0.05f);
        if (self->f50) {
            self->f3C = FUN_00108660(self->f50, 3, 0.16666f);
            self->f40 = FUN_00108660(self->f50, 3, 1.0f);
            self->f44 = FUN_00108660(self->f50, 3, 0.3333f);
            return;
        }
    } else if (self->f50) {
        if (!FUN_00108860(self->obj->pool, self->f50, self->f3C, 1)) {
            if (!self->f48) {
                m_48(o_138(self->obj), 1);
                self->f48 = 1;
                self->f3C = FUN_00108660(self->f50, 2, 1.833333f);
            } else {
                m_48(o_138(self->obj), 0);
                self->f48 = 0;
                self->phase = 1;
            }
        }
        if (self->f40 && !FUN_00108860(self->obj->pool, self->f50, self->f40, 1)) {
            self->f40 = 0;
            if (crand() < 0xCCC) {
                V3 *o, *p, *q;
                s32 r;

                pos = FUN_001894d0(self->obj, 0);
                pos.z += 10.0f;
                v3_rand(&t20);
                o = &t20;
                v3_scale(o, rsqrtf(v3_dot(&t20, &t20)));
                t10 = *o;
                t10.z = absf(t10.z);
                r = FUN_001c0498(6);
                v3_mul(&t20, &t10, 2.0f);
                FUN_001f7940(&pos, &t20, 0.5f, D_003DD888, D_003DD898, r, D_003DD8A8, 0, 0x7F808080);
                v3_rand(&t30);
                p = &t30;
                v3_scale(p, rsqrtf(v3_dot(&t30, &t30)));
                t20 = *p;
                t10 = t20;
                t10.z = absf(t10.z);
                v3_mul(&t20, &t10, 2.0f);
                FUN_001f7940(&pos, &t20, 0.5f, D_003DD888, D_003DD898, r, D_003DD8A8, 0, 0x7F808080);
                v3_rand(&t30);
                q = &t30;
                v3_scale(p, rsqrtf(v3_dot(&t30, &t30)));
                t20 = *q;
                t10 = t20;
                t10.z = absf(t10.z);
                v3_mul(&t20, &t10, 2.0f);
                FUN_001f7940(&pos, &t20, 0.5f, D_003DD888, D_003DD898, r, D_003DD8A8, 0, 0x7F808080);
                D_003F8D14.n = 0;
            }
            FUN_00225d40(self);
        }
        if (self->f44 && !FUN_00108860(self->obj->pool, self->f50, self->f44, 1))
            self->f44 = 0;
    }
    if (self->f48 && self->f40 && !self->f44) {
        f32 ang = 0.0f;
        f32 step = 0.20943951f;
        V3 *d;
        s32 i;

        pos = FUN_001894d0(self->obj, 0);
        v3_set(&t10, 1.0f, 0.0f, 1.0f);
        d = &t10;
        v3_scale(&t10, rsqrtf(v3_dot(&t10, &t10)));
        t20 = t10;
        v3_scale(&t10, 30.0f);
        for (i = 0; i < 30; i++) {
            f32 c = lib_cosf(ang);
            f32 s = lib_sinf(ang);
            f32 x = t10.x;
            f32 y = t10.y;

            t10.x = x * c + y * s;
            t10.y = -x * s + y * c;
            particle_add(i & 1 ? D_006C5EB0 : D_006C5F08, &pos, d, 0.0f);
            ang += step;
            if (i % 6 == 0) {
                V3 *o = &pos;
                V3 *p, *q;

                v3_rand(&t60);
                p = &t60;
                v3_scale(p, rsqrtf(v3_dot(&t60, &t60)));
                t50 = *p;
                v3_mul(&t40, &t50, 5.0f);
                v3_add(&t20, o, &t40);
                v3_set(&t80, 0.0f, 0.0f, 1.0f);
                v3_rand(&tA0);
                q = &tA0;
                v3_scale(q, rsqrtf(v3_dot(&tA0, &tA0)));
                t90 = *q;
                v3_add(&t70, &t80, &t90);
                v3_scale(&t70, rsqrtf(v3_dot(&t70, &t70)));
                t50 = t70;
                v3_mul(&t40, &t50, 30.0f);
                particle_add(D_006C5F60, &t20, &t40, 0.0f);
            }
        }
    }
}
