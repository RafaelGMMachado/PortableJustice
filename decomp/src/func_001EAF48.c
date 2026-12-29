/* func_001EAF48: roteiro de transformacao do heroi, por quadro (pisca a cor, troca modelo, textura e animacoes,
 * solta particulas e desfaz no fim). Devolve 0 quando se desfaz antes da hora. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 delta; s16 pad; void *fn; } VEntry;
typedef struct { VEntry *vt; } Obj;
typedef struct { char *name; s32 data; } Anim;
typedef struct { void *p; } Handle;
typedef struct { u8 pad00[0x30]; VEntry *vt; } Part;

typedef struct {
    VEntry *vt;
    u8 pad004[0x6C - 4];
    s32 f6C;
    u8 pad070[0xA8 - 0x70];
    u8 fA8[0x260 - 0xA8];
    Anim *anims;        /* 0x260 */
    u8 pad264[0x368 - 0x264];
    s32 slot;           /* 0x368 */
    u8 pad36C[0x830 - 0x36C];
    Part *part;         /* 0x830 */
} Hero;

typedef struct {
    s32 f00;
    Handle target;      /* 0x004 */
    VEntry *vt;         /* 0x008 */
    Hero *hero;         /* 0x00C */
    Anim saved[107];    /* 0x010 */
    u8 pad368[0x370 - 0x368];
    s32 start;          /* 0x370 */
    s32 f374;
    u8 pad378[0x390 - 0x378];
    f32 radius;         /* 0x390 */
    f32 height;         /* 0x394 */
    s32 f398;
    s32 skin;           /* 0x39C */
    s32 model;          /* 0x3A0 */
    s32 pad3A4;
    char *name;         /* 0x3A8 */
    s32 pad3AC;
    char file[0x40];    /* 0x3B0 */
    f32 seconds;        /* 0x3F0 */
    s32 pad3F4;
    s32 ticks;          /* 0x3F8 */
    s32 cancel;         /* 0x3FC */
    s32 grown;          /* 0x400 */
} Morph;

typedef struct { u8 pad00[0xC]; u32 fC, f10, f14; } Pad;
typedef struct { u8 pad000[0x300]; s32 kind; } Power;

extern s32 D_003F7368;
extern s32 D_003F736C;
extern u32 D_003FAD20[2];
extern Vec3 D_004D5838;
extern char D_006C3E00[];
extern char D_006C1DF8[];
extern char D_003F8A48[];
extern char D_003F8A50[];
extern char D_003F8A58[];
extern char *D_003A6638[];

extern void *handle_target(Handle *);
extern f32 FUN_001b6210(s32, Vec3 *, s32, f32);
extern Pad *player_pad_input(s32);
extern s32 FUN_001cd0f0(s32);
extern Power *FUN_001cd088(s32, s32);
extern u32 FUN_001cd158(s32, s32);
extern s64 actor_get_flags(void *);
extern void FUN_001c31a8(s32);
extern void FUN_001be448(char *);
extern void *FUN_00106a88(f32, void *, s32, s32);
extern s32 FUN_00180d48(s32);
extern void FUN_00180f88(s32, s32, Vec3 *, s32, s32, Vec3 *, f32 *, s32, f32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(char *, Vec3 *, Vec3 *, f32);
extern void *lib_memset(void *, s32, u32);
extern s32 lib_sprintf(char *, char *, ...);
extern s32 lump_get_entry(char *, char *, s32);

static inline void V3Set(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void V3Sub(Vec3 *r, Vec3 *a, Vec3 *b) { V3Set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void V3Scale(Vec3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline f32 V3Dot(Vec3 *a, Vec3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline f32 InvSqrt(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline void V3Normalize(Vec3 *v, Vec3 *ret) { V3Scale(v, InvSqrt(V3Dot(v, v))); *ret = *v; }

/* chamadas virtuais (g++ 2.95): entrada n da tabela, com o ajuste do this */
#define SELF(o, n) ((char *)(o) + ((Obj *)(o))->vt[n].delta)
static inline s32 VI(void *o, s32 n) { return ((s32 (*)(void *))((Obj *)o)->vt[n].fn)(SELF(o, n)); }
static inline Obj *VO(void *o, s32 n) { return ((Obj *(*)(void *))((Obj *)o)->vt[n].fn)(SELF(o, n)); }
static inline f32 VF(void *o, s32 n) { return ((f32 (*)(void *))((Obj *)o)->vt[n].fn)(SELF(o, n)); }
static inline Vec3 *VV(void *o, s32 n) { return ((Vec3 *(*)(void *))((Obj *)o)->vt[n].fn)(SELF(o, n)); }
static inline void VSI(void *o, s32 n, s32 a) { ((void (*)(void *, s32))((Obj *)o)->vt[n].fn)(SELF(o, n), a); }
static inline void VSF(void *o, s32 n, f32 a) { ((void (*)(void *, f32))((Obj *)o)->vt[n].fn)(SELF(o, n), a); }

static inline s32 Pressed(Pad *p, u32 m) { if ((p->f10 & m) || (p->fC & m) || (p->f14 & m)) return 1; return 0; }

#define MODEL(self) VO((self)->hero, 39)
#define TINT(self, c) VSI(MODEL(self), 11, c)
static inline u32 Pack(u8 r, u8 g, u8 b, u32 a) { return r | (g << 8) | (b << 16) | (a << 24); }
static inline u32 Rgba(u32 c, u32 a) { return Pack(c, c >> 8, c >> 16, a); }
#define OPAQUE(c) Rgba(c, 255)
#define DELETE(self) if (self) ((void (*)(void *, s32))(self)->vt[21].fn)((char *)(self) + (self)->vt[21].delta, 3)

s32 Power_EffectShapeShift_v2(Morph *self) {
    Vec3 v00, v10, v20, v30;
    char text1[0x40];
    char text2[0x40];
    Vec3 vC0, vD0;
    f32 y1, y2;
    s32 color, start, shown, solid, end, fadeEnd, out, outEnd;

    if (self->cancel) goto undo;
    if (self->grown) {
        v00 = *VV(handle_target(&self->target), 1);
        if (FUN_001b6210(D_003F7368, &v00, 7, VF(handle_target(&self->target), 5)) < 0.1f) {
            self->grown = 0;
            {
                Hero *h = self->hero;
                VEntry *e = &h->vt[6];
                char *o = (char *)h + e->delta;

                ((void (*)(void *, f32))e->fn)(o, VF(h, 5) * 2.5f);
            }
        }
    }
    if (++self->ticks > 7) {
        Pad *pad = player_pad_input(self->hero->slot);

        if (Pressed(pad, D_003FAD20[self->hero->slot])) {
            s32 n = FUN_001cd0f0(self->hero->slot);
            s32 i;

            for (i = 0; i < n; i++) {
                if (FUN_001cd088(self->hero->slot, i)->kind != 0x27) {
                    if (pad->f10 & FUN_001cd158(self->hero->slot, i)) goto undo;
                }
            }
        }
    }

    color = VI(MODEL(self), 10);
    if (actor_get_flags(self->hero) & 0x800000) {
        u32 i;

        VSI(MODEL(self), 3, self->model);
        VSF(self->hero, 8, self->height);
        VSF(self->hero, 6, self->radius);
        for (i = 0; i < 107; i++) {
            self->hero->anims[i].name = self->saved[i].name;
            self->hero->anims[i].data = self->saved[i].data;
        }
        VSI(MODEL(self), 5, self->skin);
        FUN_001c31a8(self->hero->slot);
        if (self->hero->anims[9].data) FUN_00106a88(0.5f, self->hero->fA8, self->hero->anims[9].data, 3);
        TINT(self, OPAQUE(color));
undo:
        DELETE(self);
        return 0;
    }

    start = self->start;
    shown = start + 8;
    solid = start + 10;
    fadeEnd = start + 18;
    end = solid + (s32)(self->seconds * 60.0f);
    out = end - 120;
    outEnd = end - 112;
    *&self->f374 = end - 82;

    if (D_003F736C >= solid) {
        TINT(self, OPAQUE(color));
        self->hero->f6C = 1;
    }
    if (D_003F736C < shown && D_003F736C <= solid) TINT(self, Rgba(color, 0));
    if (D_003F736C > start && D_003F736C < solid) {
        VSF(self->hero, 16, (f32)(D_003F736C - start) / (f32)(solid - start) * 0.1f + 1.0f);
        TINT(self, OPAQUE(color));
        self->hero->f6C = 1;
    }
    if (D_003F736C == solid) {
        s32 n = 0;
        s32 i;
        u32 k;
        s32 n2;
        s32 skin, model;
        s32 full;

        if (VI(MODEL(self), 2)) n = FUN_00180d48(VI(MODEL(self), 2));
        v00 = *VV(self->hero, 1);
        v00.z += VF(self->hero, 7) * 0.5f;
        for (i = 0; i < n; i++) {
            s32 anim, bones;

            V3Set(&v10, 0.0f, 0.0f, 0.0f);
            anim = VI(MODEL(self), 2);
            bones = VI(VO(VO(self->hero, 36), 8), 11);
            v20 = *VV(self->hero, 1);
            FUN_00180f88(anim, bones, &v20, VI(self->hero, 3), i, &v10, &y1, 0, 1.0f);
            V3Sub(&v30, &v10, &v00);
            V3Normalize(&v30, &v20);
            v20 = D_004D5838;
            particle_add(D_006C3E00, &v10, &v20, 0.0f);
        }

        self->model = VI(MODEL(self), 2);
        self->skin = VI(MODEL(self), 4);
        lib_memset(text1, 0, 0x40);
        lib_memset(text2, 0, 0x40);
        lib_sprintf(self->file, D_003F8A48, self->name);
        lib_sprintf(text1, D_003F8A50, self->name);
        skin = lump_get_entry(self->file, text1, 1);
        VSI(MODEL(self), 5, skin);
        {
            Obj *m = MODEL(self);

            full = OPAQUE(color);
            VSI(m, 11, full);
        }
        lib_sprintf(text2, D_003F8A58, self->name);
        model = lump_get_entry(self->file, text2, 1);
        VSI(MODEL(self), 3, model);
        self->height = VF(self->hero, 7);
        self->radius = VF(self->hero, 5);
        self->grown = 1;
        VSF(self->hero, 16, 1.0f);
        TINT(self, full);
        for (k = 1; k < 107; k++) {
            self->hero->anims[k].name = D_003A6638[k];
            self->hero->anims[k].data = lump_get_entry(self->file, D_003A6638[k], 1);
        }
        FUN_001c31a8(self->hero->slot);
        FUN_001be448(D_006C1DF8 + self->hero->slot * 0x5AC);

        n2 = 0;
        if (VI(MODEL(self), 2)) n2 = FUN_00180d48(VI(MODEL(self), 2));
        v10 = *VV(self->hero, 1);
        v10.z += VF(self->hero, 7) * 0.5f;
        for (i = 0; i < n2; i++) {
            s32 anim, bones;

            V3Set(&v20, 0.0f, 0.0f, 0.0f);
            anim = VI(MODEL(self), 2);
            bones = VI(VO(VO(self->hero, 36), 8), 11);
            vC0 = *VV(self->hero, 1);
            FUN_00180f88(anim, bones, &vC0, VI(self->hero, 3), i, &v20, &y2, 0, 1.0f);
            V3Sub(&vD0, &v20, &v10);
            V3Normalize(&vD0, &vC0);
            particle_add(D_006C3E00, &v20, &vC0, 0.0f);
        }
    }
    if (D_003F736C >= solid && D_003F736C < fadeEnd) {
        f32 t = (f32)(D_003F736C - solid) / (f32)(fadeEnd - solid);

        TINT(self, Rgba(color, 255 - (s32)(t * 255.0f)));
    }
    if (D_003F736C >= fadeEnd && D_003F736C <= out) {
        TINT(self, Rgba(color, 0));
        self->f398 = 1;
    } else {
        Part *p = self->hero->part;

        ((void (*)(void *))p->vt[2].fn)((char *)p + p->vt[2].delta);
    }
    if (D_003F736C >= out && D_003F736C < outEnd) {
        f32 t = (f32)(D_003F736C - out) / (f32)(outEnd - out);

        TINT(self, Rgba(color, (s32)(t * 255.0f)));
    }
    if (D_003F736C == end) DELETE(self);
    return 1;
}
