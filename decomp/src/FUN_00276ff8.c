/* FUN_00276ff8: desenha um personagem: matriz, tinta, brilhos nos ossos, sombra, poeira dos pes e o modelo (com a
   capa, se houver). Devolve o identificador da sombra. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][3]; } Mtx;
typedef struct { s16 r, g, b, a; } C4;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VEnt;
typedef struct { VEnt *vt; } Obj;
typedef struct Self {
    VEnt *vt;
    char pad4[0xC];
    u8 alpha;               /* 0x10 */
    char pad11[0x1F];
    s32 props;              /* 0x30 */
    char pad34[0x38];
    s32 noCape;             /* 0x6C */
    char pad70[0x198];
    u16 yaw;                /* 0x208 */
} Self;
typedef struct { char pad0[0x3A0]; void *model; } Cape;
typedef union { C4 c; V3 v; } Tmp;      /* o original usa o mesmo espaco da pilha */

extern u32 D_003F7278;
extern s32 D_003F736C, D_003F7368, D_003FAC0C;
asm(".extern D_003F9728, 8");
extern C4 D_003F9728;
asm(".extern D_003F9730, 8");
extern char *D_003F9730[2];
extern char D_003E3B10[];
extern V3 D_004D5B18;

extern void *lib_memset(void *, s32, u32);
extern void FUN_00274640(V3 *, Self *);
extern void FUN_001430c8(Mtx *, V3 *, s16, f32);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void FUN_001726d8(C4 *);
extern void FUN_00172608(C4 *);
extern s32 FUN_00180d48(void *);
#ifdef __mips__
extern void FUN_00180e30(void *, s32);
#else
extern void FUN_00180e30(void *, long long);
#endif
extern s32 FUN_00180e10(void *, s32);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, f32 *, s32, f32);
extern f32 FUN_00142d50(s32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);
#ifdef __mips__
extern s32 FUN_001804c8(void *, s32, Mtx *, f32, f32, s32, void *, s32);
#else
extern s32 FUN_001804c8(f32, f32, void *, s32, Mtx *, s32, void *, s32);
#endif
extern void FUN_0017ea88(f32);
#ifdef __mips__
extern void FUN_0017eac8(void *, void *, s32);
#else
extern void FUN_0017eac8(void *, void *, long long);
#endif
#ifdef __mips__
extern void FUN_0017eb70(s32, Mtx *, f32, s32);
#else
extern void FUN_0017eb70(f32, s32, Mtx *, s32);
#endif
extern char *FUN_00185588(s32, char *, s32);
extern s32 lib_sscanf(const char *, const char *, ...);
extern void FUN_00274488(s16, s16, s16, s16, s16, f32, s32);
extern f32 visibility_at(s32, V3 *);
extern void FUN_00172050(f32);
extern void FUN_0017e9c8(s32);
extern s32 gs_send_registers(void *, s32, s32, V3 *, Mtx *, void *, s32, s32, s32);
#ifdef __mips__
extern void FUN_00112ed8(Cape *, V3 *, f32, f32, s32);
#else
extern void FUN_00112ed8(Cape *, V3 *, s32, f32, f32);
#endif
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);

typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
static inline void *vc(void *o, s32 n) { VEnt *e = &((Obj *)o)->vt[n]; return e->fn((char *)o + e->delta); }
static inline s32 vci(void *o, s32 n) { VEnt *e = &((Obj *)o)->vt[n]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 vcf(void *o, s32 n) { VEnt *e = &((Obj *)o)->vt[n]; return ((FltFn)e->fn)((char *)o + e->delta); }
#define MODEL(s) vc(s, 39)
#define ANIM(s) vc(vc(vc(s, 36), 8), 11)
/* modulo em asm inline: o escalonador do ee-gcc trata a instrucao com latencia 1, como no original */
#ifdef __mips__
static inline f32 aabs(f32 v) { f32 r; __asm__("abs.s %0,%1" : "=f"(r) : "f"(v)); return r; }
#else
static inline f32 aabs(f32 v) { return __builtin_fabsf(v); }
#endif
static inline void set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void add(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
static inline const s32 *min(const s32 *a, const s32 *b) { return *b < *a ? b : a; }
static inline s32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline void color(C4 *c, u32 v) { c->r = v & 0xFF; c->g = (v >> 8) & 0xFF; c->b = (v >> 16) & 0xFF; c->a = 0; }

s32 FUN_00276ff8(Self *self, void *model, s32 tex, Cape *cape, void *over)
{
    Mtx m;
    V3 pos, center;
    Tmp u;
    C4 rgb __attribute__((aligned(16)));
    V3 dir, off, tmp;
    s32 fifty;
    union { s32 v; void *p; } cnt;
    f32 outY;
    s32 a, b, c, d, e;
    f32 f;
    Mtx *mp = &m;
    V3 *pp;
    s32 tint = 0;
    s32 shadow, i;
    f32 h, k;

    lib_memset(mp, 0, 0x30);
    pp = &pos;
    FUN_00274640(pp, self);
    FUN_001430c8(mp, pp, vci(self, 3) + 0x4000, vcf(self, 15));
    set(&center, pos.x, pos.y, pos.z + vcf(self, 7) * 0.5f);
    if (actor_get_flags(self) & 0x400000) {
        FUN_001726d8(&D_003F9728);
    } else {
        u32 v = vci(MODEL(self), 10);
        u32 al;
        color(&rgb, v);
        u.c = rgb;
        FUN_00172608(&u.c);
        al = (v >> 24) & 0xFF;
        tint = (f32)al / 255.0f * 128.0f;
    }
    if (vci(MODEL(self), 12)) {
        s32 done = 0;
        s32 n;
        u32 seed;
        s32 miss = 0;
        u32 col = vci(MODEL(self), 12);

        cnt.v = FUN_00180d48(model);
        FUN_00180e30(model, vci(MODEL(self), 6));
        seed = D_003F7278;
        n = *min((fifty = 50, &fifty), &cnt.v);
        D_003F7278 = 0xFF00FF;
        while (done < n) {
            s32 bone = rnd() % (cnt.v - 1);
            if (FUN_00180e10(model, bone)) {
                f32 y;
                miss = 0;
                done++;
                u.v.x = 0; u.v.y = 0; u.v.z = 0;
                FUN_00180f88(model, ANIM(self), pp, vci(self, 3), bone, &u.v, &outY, 0, vcf(self, 15));
                y = outY;
                face_sprite_add(&u.v, -12.856f, y + FUN_00142d50(D_003F736C << 10) * 250.0f, col & 0xFF, (col >> 8) & 0xFF,
                             (col >> 16) & 0xFF, col >> 24, D_003FAC0C, (s16)(D_003F736C << 6), 7);
            } else {
                miss++;
                if (miss == 5) {
                    miss = 0;
                    done++;
                }
            }
        }
        D_003F7278 = seed;
    }
    shadow = 0;
    h = ((V3 *)vc(self, 1))->z - vcf(MODEL(self), 16);
    if (((vci(MODEL(self), 14) ^ 1) & 1) && h < 288.0f && h + vcf(self, 7) >= 0.0f) {
        if (over) {
#ifdef __mips__
            shadow = FUN_001804c8(over, 1, &m, vcf(MODEL(self), 16), self->alpha, vci(MODEL(self), 6), ANIM(self), 0);
#else
            shadow = FUN_001804c8(vcf(MODEL(self), 16), self->alpha, over, 1, &m, vci(MODEL(self), 6), ANIM(self), 0);
#endif
        } else if (cape && !self->noCape) {
            FUN_0017ea88(self->alpha);
            FUN_0017eac8(model, ANIM(self), vci(MODEL(self), 6));
            FUN_0017eac8(cape->model, 0, -1);
#ifdef __mips__
            FUN_0017eb70(1, &m, vcf(MODEL(self), 16), 0);
#else
            FUN_0017eb70(vcf(MODEL(self), 16), 1, &m, 0);
#endif
        } else {
#ifdef __mips__
            shadow = FUN_001804c8(model, 1, &m, vcf(MODEL(self), 16), self->alpha, vci(MODEL(self), 6), ANIM(self), 0);
#else
            shadow = FUN_001804c8(vcf(MODEL(self), 16), self->alpha, model, 1, &m, vci(MODEL(self), 6), ANIM(self), 0);
#endif
        }
    }
    if (vci(vc(self, 41), 7) & 0x80000) {
        s32 first = 1;
        for (i = 0; i < 2; i++) {
            char *s = FUN_00185588(self->props, D_003F9730[i], 0);
            if (s) {
                a = 0; b = 0; c = 0; d = 0; e = 0; f = 0;
                lib_sscanf(s, D_003E3B10, &a, &b, &c, &d, &e, &f);
                FUN_00274488(self->yaw + (a << 8), b << 8, c, d, e, f, first);
            }
            first = 0;
        }
    }
    u.v = *(V3 *)vc(self, 1);
    h = vcf(MODEL(self), 16);
    k = __builtin_fabsf(u.v.z - h + vcf(self, 7) * 0.5f) / aabs(D_004D5B18.z);
    dir = D_004D5B18;
    set(&off, -k * dir.x, -k * dir.y, 0);
    set(&tmp, u.v.x, u.v.y, vcf(MODEL(self), 16));
    add(&off, &tmp);
    FUN_00172050(visibility_at(D_003F7368, &off));
    if (tint) FUN_0017e9c8(tint);
    do {    /* a nota de laco alinha o rotulo que vem depois do if */
        shadow = gs_send_registers(model, tex, 1, &center, &m, ANIM(self), vci(MODEL(self), 6), shadow, 0);
    } while (0);
    if (cape && !self->noCape) {
        if (tint) FUN_0017e9c8(tint);
#ifdef __mips__
        FUN_00112ed8(cape, &center, self->alpha, vcf(MODEL(self), 16), 3);
#else
        FUN_00112ed8(cape, &center, 3, self->alpha, vcf(MODEL(self), 16));
#endif
    }
    FUN_0017ea50();
    FUN_00172898();
    FUN_00188fd0(self, actor_get_flags(self) & ~0x400000);
    return shadow;
}
