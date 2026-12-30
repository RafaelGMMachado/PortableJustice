/* FUN_0029edd8: quadro de um objeto solto do cenario (Prop): gravidade, batida em outros objetos, contato dos
 * vertices da caixa com o chao, parede, e a troca pelo objeto quebrado ou parado no fim. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Key { s32 name; s32 hash; s32 pad[2]; } Key;
typedef struct { s16 x, y, z; } SV3;
typedef union { V3 v; f32 w[4]; } V4;
typedef struct { s64 a, b; s32 c; u8 d; } Name21;
typedef struct { s64 a, b; s32 c; u16 d; } Name22;

typedef union Fr { /* vagas de 16 bytes da pilha, divididas entre os trechos; S(0x20) = sp+0x20 */
    V4 s[7];
    struct { V4 p; char name[64]; V4 q; } a;
    struct { V4 v[6]; Any *list[8]; char buf[128]; Key k0, k1, k2; s64 mask; f32 dist; } b;
    struct { V4 v[5]; union { Name21 a; Name22 b; char s[32]; } name; } c;
} Fr;
#define S(off) (fr.s[(off) >> 4].v)

typedef struct Prop {
    VEnt *vt;               /* 0x000 */
    u8 p4[4];
    f32 radius;             /* 0x008 */
    u8 pC[4];
    u8 f10;                 /* 0x010 */
    u8 p11[0x2C - 0x11];
    char *surface;          /* 0x02C */
    u8 p30[0x58 - 0x30];
    char f58[0x10];         /* 0x058 */
    char f68[0x40];         /* 0x068 */
    char fA8[0x40];         /* 0x0A8 */
    V3 center;              /* 0x0E8 */
    f32 fF4, fF8;
    u8 pFC[0x104 - 0xFC];
    f32 m[4][3];            /* 0x104 */
    s32 flags;              /* 0x134 */
    u8 p138[0x184 - 0x138];
    s32 f184;               /* 0x184 */
    f32 dt;                 /* 0x188 */
    u8 p18C[4];
    f32 invMass;            /* 0x190: corpo rigido */
    V3 invIn;               /* 0x194 */
    V3 pos;                 /* 0x1A0 */
    u8 p1AC[0x1BC - 0x1AC];
    V3 vel;                 /* 0x1BC */
    V3 rot;                 /* 0x1C8 */
    f32 r[3][3];            /* 0x1D4 */
    u8 p1F8[0x22C - 0x1F8];
    s32 skip;               /* 0x22C */
    f32 bounce;             /* 0x230 */
    f32 scale;              /* 0x234 */
    f32 ground;             /* 0x238 */
    s32 hit;                /* 0x23C */
    s32 splash;             /* 0x240 */
    s8 f244;
    u8 f245;
} Prop;

struct Hero { u8 p0[0x6C]; Any *obj; u8 p70[0xB8 - 0x70]; };
extern struct Hero D_006C2D60[];
extern struct { Any *p; } D_003F7540; /* campo de struct: a leitura espera a gravacao anterior */
extern s32 D_003F736C, D_003F7368, D_003FAA60, D_003F85F8, D_003FABE0;
extern f32 D_003F737C;
extern char D_003F98A0[], D_003F98A8[], D_003E5060[], D_003E5080[], D_003E5090[], D_003E50D0[], D_004D5838[];
extern Name21 D_003E50A0[];
extern Name22 D_003E50B8[];

#ifdef __mips__
extern s32 FUN_001bb488(s32, V3 *, f32, s32 *);
#else
extern s32 FUN_001bb488(s32, V3 *, s32 *, f32);
#endif
extern s32 FUN_001bb550(s32, V3 *, f32, f32);
extern u32 FUN_00188c60(void *);
extern s32 lib_sprintf(char *, const char *, ...);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00182890(V3 *, V3 *, Any **, s32);
extern s32 FUN_002ca5a0(void *, V3 *);
extern s64 actor_get_flags(void *);
extern s32 FUN_001864b8(void *, void *, f32 *, s32);
extern void FUN_00124be0(V3 *, f32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_0029e7b0(void *, s32);
extern void gads_manager_create(void);
extern Key *string_key_make(Key *, char *);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern SV3 *FUN_0017d7f0(void *, s32);
extern void FUN_001423f8(V3 *, f32 (*)[3], V3 *);
extern void FUN_00108cd8(f32 *, V3 *, V3 *);
extern void FUN_00108e08(f32 *, V3 *, V3 *, f32);
extern void FUN_00109388(f32 *, V3 *, V3 *, V3 *, V3 *);
extern void FUN_00109150(f32 *, V3 *, V3 *, f32);
extern f32 FUN_001b5610(s32, V3 *, f32);
extern f32 FUN_001b74e0(s32, V3 *, V3 *, f32, s32, V3 *, s32);
extern void FUN_001583e0(V3 *, V3 *, f32, f32, s32, s32, s32);
extern s32 FUN_002a0030(void *);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern void StaticFire_construct_00149bb8(void *, V3 *, s32, f32, f32, s32, s32);
#else
extern void StaticFire_construct_00149bb8(void *, V3 *, s32, s32, s32, f32, f32);
#endif
extern s16 FUN_0029d0b0(void *);
extern void FUN_0029d0b8(void *, s32);
extern u8 FUN_0029d100(void *);
extern void FUN_002970f0(V3 *, f32);
extern void FUN_00182110(void *);
extern void FUN_00142318(f32 (*)[3], f32);
extern void FUN_00142168(f32 (*)[3], f32, f32, f32);
extern Prop *Prop_construct_0029c490(void *, V3 *, void *, void *, void *, u64, s32, f32 (*)[3]);
#ifdef __mips__
extern Prop *Prop_construct_0029c728(void *, V3 *, void *, void *, u64, s32, f32 (*)[3]);
#else
extern Prop *Prop_construct_0029c728(void *, V3 *, void *, void *, TargetMask, s32, f32 (*)[3]);
#endif
extern void debug_print(s32, const char *, ...);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_acc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
static inline void v3_mul(V3 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }

static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
/* devolve o proprio vetor, como o operador do C++ */
static inline V3 *v3_scaled(V3 *r, f32 k) { v3_set(r, r->x * k, r->y * k, r->z * k); return r; }
static inline void *vcall(void *o, s32 n) {
    VEnt *e = &((Any *)o)->vt[n];
    return e->fn((char *)o + e->delta);
}
static inline V3 *get_pos(void *o) { return vcall(o, 1); }
static inline void set_pos(void *o, V3 *p) {
    VEnt *e = &((Any *)o)->vt[2];
    e->fn((char *)o + e->delta, p);
}
static inline u64 get_mask(void *o) {
    VEnt *e = &((Any *)o)->vt[6];
    return ((u64 (*)())e->fn)((char *)o + e->delta);
}
static inline s32 get_kind(void *o) {
    VEnt *e = &((Any *)o)->vt[13];
    return ((s32 (*)())e->fn)((char *)o + e->delta);
}
static inline f32 sq(f32 x) { return x * x; }
static inline Any *get_db(void) {
    if (D_003F7540.p == 0) gads_manager_create();
    return D_003F7540.p;
}
static inline s32 find(Key *a, Key *b, Key *c, char *name, char *field, char *table) {
    Any *db = get_db();
    VEnt *e = &db->vt[12];
    char *self = (char *)db + e->delta;

    string_key_make(a, name);
    string_key_make(b, field);
    string_key_make(c, table);
    return ((s32 (*)())e->fn)(self, a, b, c);
}

static inline void copy21(Name21 *d, Name21 *s) { d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; }
static inline void copy22(Name22 *d, Name22 *s) { d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; }

void PhProp_v23(Prop *self) {
    Fr fr;

    if (self->splash == 0 && !(D_003F736C & 7)) {
        S(0x00) = *get_pos(self);
#ifdef __mips__
        if (FUN_001bb488(D_003F7368, &S(0x00), 12.0f, 0)) {
#else
        if (FUN_001bb488(D_003F7368, &S(0x00), 0, 12.0f)) {
#endif
            self->splash = 1;
            lib_sprintf(fr.a.name, D_003E5060, FUN_00188c60(self) % 1 + 1); /* so ha uma animacao */
            FUN_001a43f8(lump_get_entry(D_003F98A0, fr.a.name, 1), self, 0.2f);
            S(0x50) = *get_pos(self);
            FUN_001bb550(D_003F7368, &S(0x50), 700.0f, 24.0f);
        }
    }
    {
        if (D_003FAA60 & 0x100) {
            self->vel.z -= D_003F737C * (1.0f / 60.0f) * 0.006f / self->invMass;
        } else {
            self->vel.z -= D_003F737C * (1.0f / 60.0f) * 0.02f / self->invMass;
        }
    }
    {
        s32 touch = 0;
        f32 lim;

        v3_set(&S(0x00), 0.0f, 0.0f, 0.0f);
        v3_set(&S(0x10), 0.0f, 0.0f, 0.0f);
        self->hit = 0;
        if (self->flags & 0x200) {
            s32 i;

            fr.b.mask = ((s64)0xB002 << 22) | 0x200;
            FUN_00181bb8(&fr.b.mask);
            v3_set(&S(0x30), 18.0f, 18.0f, 18.0f);
            v3_sub(&S(0x20), &self->pos, &S(0x30));
            v3_set(&S(0x40), 18.0f, 18.0f, 18.0f);
            v3_add(&S(0x30), &self->pos, &S(0x40));
            FUN_00182890(&S(0x20), &S(0x30), fr.b.list, 8);
            FUN_00181bd0();
            for (i = 0; fr.b.list[i]; i++) {
                Any *o = fr.b.list[i];

                if (FUN_002ca5a0(self, get_pos(o)) < 0x79) {
                    s32 ok = 1;

                    if (actor_get_flags(o) & 0x2000) {
                        s32 r = FUN_001864b8(self, o, &fr.b.dist, 0) & 2;

                        ok = r != 0;
                    }
                    if (ok) {
                        FUN_00124be0(get_pos(self), 0.5f);
                        FUN_00163408(50.0f, 50.0f, o, self, 0x4000000, 0, 0, 0, 0);
                        self->fF4 *= -0.15f;
                        self->fF8 *= -0.15f;
                        {
                            Any *c = vcall(self, 35);
                            VEnt *e = &c->vt[6];
                            e->fn((char *)c + e->delta, self, D_004D5838);
                        }
                        FUN_0029e7b0(self, 0x2A);
                        self->flags &= ~0x200;
                        {
                            s32 n = find(&fr.b.k0, &fr.b.k1, &fr.b.k2, D_003E5080, self->surface, D_003F98A8);

                            lib_sprintf(fr.b.buf, D_003E5090, n, get_kind(self));
                        }
                        {
                            void *f = lump_get_entry(D_003F98A0, fr.b.buf, 1);
                            S(0x40) = *get_pos(self);
                            FUN_001a4640(f, &S(0x40), 1.0f);
                        }
                        break;
                    }
                }
            }
        }
        {
            f32 top = self->ground + 2.0f;
            s32 node = 0;
            u64 bits = get_mask(vcall(self, 39));

            while (bits) {
                s32 off = (bits & 1) == 0; /* parte desligada */

                if (!off) {
                    SV3 *box = FUN_0017d7f0(vcall(vcall(self, 39), 2), node);
                    s32 j;

                    for (j = 0; j < 8; j++) {
                        v3_set(&S(0x20), box[j].x - self->center.x, box[j].y - self->center.y, box[j].z - self->center.z);
                        if (!(S(0x20).x * self->r[2][0] + S(0x20).y * self->r[2][1] + S(0x20).z * self->r[2][2] + self->pos.z >= top)) {
                            FUN_001423f8(&S(0x20), self->r, &S(0x20));
                            v3_acc(&S(0x20), &self->pos);
                            if (self->skip) {
                                self->skip--;
                            } else if (S(0x20).z < top) {
                                f32 vz;
                                f32 d, imp;

                                v3_set(&S(0x30), 0.0f, 0.0f, 1.0f);
                                v3_set(&S(0x40), 0.0f, 0.0f, 0.0f);
                                touch = 1;
                                FUN_00108cd8(&self->invMass, &S(0x20), &S(0x40));
                                vz = S(0x40).z;
                                if (vz < -1.0f && self->splash == 0) {
                                    s32 ok = 1;

                                    if (self->flags & 4) copy21(&fr.c.name.a, D_003E50A0);
                                    else if (self->flags & 8) copy22(&fr.c.name.b, D_003E50B8);
                                    else ok = 0;
                                    if (ok) FUN_001a43f8(lump_get_entry(D_003F98A0, fr.c.name.s, 1), self, 1.0f);
                                }
                                if (vz < 0.0f) {
                                    FUN_00108e08(&self->invMass, &S(0x20), &S(0x30), self->bounce);
                                    self->hit = 1;
                                }
                                d = top - S(0x20).z;
                                if (d > 1.0f) d = 1.0f;
                                imp = d * 0.006f;
                                if (imp > 0.0f) {
                                    v3_set(&S(0x50), 0.0f, 0.0f, imp);
                                    FUN_00109388(&self->invMass, &S(0x20), &S(0x50), &S(0x00), &S(0x10));
                                }
                            }
                        }
                    }
                }
                bits >>= 1;
                node++;
            }
        }
        lim = 0.1f;
        if (self->rot.x * self->invIn.x > lim) self->rot.x = lim / self->invIn.x;
        if (self->rot.x * self->invIn.x < -lim) self->rot.x = -lim / self->invIn.x;
        if (self->rot.y * self->invIn.y > lim) self->rot.y = lim / self->invIn.y;
        if (self->rot.y * self->invIn.y < -lim) self->rot.y = -lim / self->invIn.y;
        if (self->rot.z * self->invIn.z > lim) self->rot.z = lim / self->invIn.z;
        if (self->rot.z * self->invIn.z < -lim) self->rot.z = -lim / self->invIn.z;
        FUN_00109150(&self->invMass, &S(0x00), &S(0x10), self->dt);
        if (touch) {
            self->vel.x *= 0.95f;
            self->vel.y *= 0.95f;
        }
        self->rot.x *= 0.95f;
        self->rot.y *= 0.95f;
        self->rot.z *= 0.95f;
        set_pos(self, &self->pos);
        {
            f32 h;

            v3_set(&S(0x20), self->vel.x * self->invMass, self->vel.y * self->invMass, 0.0f);
            self->pos.z += self->vel.z * self->invMass * sq(self->dt);
            S(0x30) = *get_pos(self);
            h = FUN_001b5610(D_003F7368, &S(0x30), self->radius);
            self->ground = h;
            if (get_pos(self)->z - 0.01f <= h) {
                VEnt *e = &self->vt[2];
                char *o = (char *)self + e->delta;

                v3_set(&S(0x30), get_pos(self)->x, get_pos(self)->y, h);
                e->fn(o, &S(0x30));
            }
            if (S(0x20).x * S(0x20).x + S(0x20).y * S(0x20).y > 0.001f) {
                f32 t;

                v3_set(&S(0x30), 0.0f, 0.0f, 0.0f);
                S(0x40) = *get_pos(self);
                t = FUN_001b74e0(D_003F7368, &S(0x40), &S(0x20), self->radius, 1, &S(0x30), 0) * self->dt;
                v3_acc(&S(0x40), v3_scaled(&S(0x20), t));
                set_pos(self, &S(0x40));
                if (t < 1.0f) {
                    f32 d = -(S(0x30).x * self->vel.x + S(0x30).y * self->vel.y) + 0.001f;

                    if (d > 0.0f) {
                        self->vel.x += S(0x30).x * d * 1.5f;
                        self->vel.y += S(0x30).y * d * 1.5f;
                    }
                }
                if (self->f244) {
                    v3_set(&S(0x50), 0.0f, 0.0f, 0.0f);
                    S(0x60) = *get_pos(self);
                    FUN_00108cd8(&self->invMass, &S(0x60), &S(0x50));
                    FUN_001583e0(&self->pos, &S(0x50), self->f10 * 0.8f, 1.0f, 0, 0, 0);
                }
            }
            self->pos.x = get_pos(self)->x;
            self->pos.y = get_pos(self)->y;
            if (self->f244 == 1 && !FUN_002a0030(self)) {
                void *o;

                self->f244 = 2;
                o = FUN_0017b380(0x4B8);
                S(0x30) = *get_pos(self);
#ifdef __mips__
                StaticFire_construct_00149bb8(o, &S(0x30), (FUN_00188c60(self) % 8 + 2) * 60, 240.0f, 0.5f, 0, 0);
#else
                StaticFire_construct_00149bb8(o, &S(0x30), (FUN_00188c60(self) % 8 + 2) * 60, 0, 0, 240.0f, 0.5f);
#endif
            }
            if (self->f245) self->f245--;
            if (self->flags & 0x80) FUN_0029d0b8(self, (s16)(FUN_0029d0b0(self) - 1));
            if ((self->flags & 0x20) && FUN_0029d0b0(self) < 0) {
                if (self->flags & 0x100) {
                    S(0x30) = *get_pos(self);
                    FUN_002970f0(&S(0x30), 0.5f);
                    FUN_00182110(self);
                    return;
                }
                if (FUN_0029d0b0(self) < -FUN_0029d100(self)) FUN_00182110(self);
            } else if (self->f245 == 0 || !FUN_002a0030(self)) {
                s32 i, j;
                Prop *o;

                for (i = 0; i < 3; i++)
                    for (j = 0; j < 3; j++) self->m[i][j] = self->r[j][i];
                self->m[3][0] = self->pos.x;
                self->m[3][1] = self->pos.y;
                self->m[3][2] = self->pos.z;
                FUN_00142318(self->m, self->scale);
                FUN_00142168(self->m, -self->center.x, -self->center.y, -self->center.z);
                if (self->f58[0]) {
                    void *mem = FUN_0017b380(0x190);
                    S(0x30) = *get_pos(self);
                    o = Prop_construct_0029c490(mem, &S(0x30), self->f58, self->f68, self->fA8, get_mask(vcall(self, 39)), self->flags, self->m);
                } else {
                    void *mem = FUN_0017b380(0x190);
                    S(0x30) = *get_pos(self);
                    o = Prop_construct_0029c728(mem, &S(0x30), vcall(vcall(self, 39), 2), vcall(vcall(self, 39), 4), get_mask(vcall(self, 39)), self->flags, self->m);
                }
                if (o) {
                    if (self->flags & 0x400) o->f184 = 1;
                    FUN_0029d0b8(o, FUN_0029d0b0(self));
                }
                FUN_00182110(self);
                return;
            }
        }
        if (D_003F85F8 > 0 && D_003FABE0 >= 0 && D_006C2D60[D_003FABE0].obj) {
            if (get_pos(self)->z + 540.0f < get_pos(D_006C2D60[D_003FABE0].obj)->z) {
                debug_print(2, D_003E50D0, D_003FABE0);
                FUN_00182110(self);
            }
        }
    }
}
