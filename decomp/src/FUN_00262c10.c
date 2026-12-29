#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; s16 yaw; char pad6[0x26]; char *name; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;

extern void FUN_002ed568(void *boss, s32 n);
extern void *FUN_00296300(void);
extern void FUN_00296a88(void *mgr, s16 a, s16 b);
extern void FUN_00259790(void *o, u32 bone, V3 *pos, V3 *dir);
extern void FUN_00155c80(BYREF(V3) pos, f32 scale, void *e1, void *e2, void *e3, s32 quiet);
extern void FUN_002982d0(BYREF(V3) pos, s32 n);
extern void FUN_002996f8(BYREF(V3) pos);
extern void FUN_002994d8(BYREF(V3) from, BYREF(V3) to, s32 n);
extern void FUN_00297c30(BYREF(V3) pos, s32 n, f32 k);
extern void FUN_002d3a58(void *o);
extern void FUN_00138330(void *o, f32 k);
extern void FUN_002a6ac0(s32 on);
extern void FUN_00122eb8(void *o, s32 a, s32 b);
extern void FUN_0011ba58(void *o, s32 n);
extern void FUN_0011c250(void *o, s32 n);
extern void FUN_002a3b68(void *o);
extern void *FUN_002539c8(s32 team, void *o);
extern void *FUN_0017b380(s32 size);
extern void SmokeGen_construct(void *self, BYREF(V3) pos, s32 a, s32 b);
extern void FUN_0012bbc0(f32 k, void *o);
extern void FUN_00156ab8(BYREF(V3) pos, V3 *dir, s32 quiet, s32 count, f32 scale);
extern void *D_003F9A94;
extern u32 D_003F7278;
extern char D_006C7400[];
extern V3 D_004D5838;

static inline V3 *vpos(Obj *o) {
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_zero(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void handle_open(Handle *h, s32 id) {
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline void *handle_get(Handle *h) { return h->p != 0 ? h->p : D_006C7400; }

/* Comando de script: efeito especial args[2] no ator args[1] (nomes sao hipoteses). */
s32 FUN_00262c10(void *ctx, s32 *args) {
    Handle h;

    handle_open(&h, args[1]);
    if (args[2] == 13 && D_003F9A94 != 0) FUN_002ed568(D_003F9A94, args[3]);
    if (args[2] == 20) FUN_00296a88(FUN_00296300(), args[3], args[4]);
    if (h.p != 0) {
        V3 pos;
        V3 dir;
        V3 from;
        V3 to;
        V3 d;
        f32 pct;

        v3_zero(&pos);
        v3_zero(&dir);
        FUN_00259790(FUN_00393d48(&h), args[3], &pos, &dir);
        pct = (f32)args[4] / 100.0f;
        switch (args[2]) {
        case 1:
            FUN_00155c80(BYREF_ARG(pos), (f32)args[4] / 20.0f, 0, 0, 0, 0);
            break;
        case 2:
            FUN_002982d0(BYREF_ARG(pos), args[4]);
            break;
        case 3:
            FUN_002996f8(BYREF_ARG(pos));
            break;
        case 4:
            if (rnd() % 100 < 2) {
                v3_zero(&from);
                FUN_00259790(FUN_00393d48(&h), args[3], &from, &dir);
                v3_mul(&d, &dir, 25.0f);
                v3_add(&to, &from, &d);
                FUN_002994d8(BYREF_ARG(from), BYREF_ARG(to), 30);
            }
            break;
        case 5:
            FUN_00297c30(BYREF_ARG(pos), 5, pct * 10.0f);
            break;
        case 6:
            FUN_002d3a58(handle_get(&h));
            break;
        case 7:
            FUN_00138330(FUN_00393d48(&h), 100.0f);
            break;
        case 10:
            FUN_002a6ac0(1);
            break;
        case 11:
            FUN_002a6ac0(0);
            break;
        case 12:
            FUN_00122eb8(handle_get(&h), args[4], args[5]);
            break;
        case 14:
            FUN_0011ba58(handle_get(&h), args[3]);
            break;
        case 18:
            FUN_0011c250(handle_get(&h), args[3]);
            break;
        case 15:
            FUN_002a3b68(handle_get(&h));
            break;
        case 16:
            FUN_002539c8((u16)(rnd() % 3), handle_get(&h));
            break;
        case 17:
            FUN_002539c8((u16)(rnd() % 6), handle_get(&h));
            break;
        case 19: { /* o original reaproveita o espaco de `from` */
            void *mem = FUN_0017b380(0x498);

            {
                Obj *o;

                if (h.p != 0) o = h.p;
                else o = (Obj *)D_006C7400;
                from = *vpos(o);
            }
            SmokeGen_construct(mem, BYREF_ARG(from), 0, 0);
            break;
        }
        case 21:
            FUN_0012bbc0(pct, handle_get(&h));
            break;
        case 22:
            FUN_00156ab8(BYREF_ARG(pos), &D_004D5838, 0, 30, (f32)args[4]);
            break;
        }
    }
    return 0;
}
