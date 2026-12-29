/* FUN_002a7e20: efeito ao aterrissar: som opcional e empurrao nos objetos proximos.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
struct VE { s16 d; s16 i; void *f; };
struct Sub { s32 p0; char *vt; };
struct Self {
    char *vt;               /* 0x00 */
    char p4[0x2C];
    s32 f30;                /* 0x30 */
    char p34[0x24];
    struct Sub *f58;        /* 0x58 */
    char p5C[4];
    s32 f60;                /* 0x60 */
    s32 f64;                /* 0x64 */
    s32 f68;                /* 0x68 */
    void *f6C;              /* 0x6C */
    void *f70;              /* 0x70 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }

extern s32 FUN_00119690(void);
extern void *lump_get_entry(char *, const char *, s32);
extern s32 FUN_00181f50(void *, s32);
extern void FUN_00182890(V3 *, V3 *, struct Self **, s32);
extern char *FUN_00185588(s32, const char *, s32);
extern s32 FUN_001856a0(struct Self *, struct Self *, V2 *);
extern s32 FUN_00185af8(struct Self *, struct Self *, V2 *);
extern s32 FUN_00185e30(struct Self *, struct Self *, V2 *, s32 *, s32);
extern void FUN_00186828(struct Self *, V3 *, s32, s32, s32, s32);
extern s64 actor_get_flags(struct Self *);
extern void FUN_001a36b8(s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void *lib_memset(void *, s32, s32);
extern char *lib_strcat(char *, const char *);
extern char *lib_strcpy(char *, const char *);
extern s32 lib_strstr(const char *, const char *);

extern const char D_003F9960[];
extern const char D_003F9968[];
extern const char D_003E57B8[];
extern const char D_003E57C8[];
extern struct { s64 v; } D_003F7D88;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3_scale(V3 *o, V3 *a, f32 k)
{
    v3_set(o, a->x * k, a->y * k, a->z * k);
}
static inline void v3_addto(V3 *v, V3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}
static inline void v3_subfrom(V3 *v, V3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}
static inline void push(struct Self *o, struct Self *self, V2 *d, V3 *v)
{
    s32 t;

    t = 0;
    if (FUN_00185e30(o, self, d, &t, 0) & 2) {
        v3_set(v, d->x, d->y, 0.0f);
        FUN_00186828(o, v, 0, 0, 0, 0);
    }
}

void PlanerForceField_v23(struct Self *self)
{
    if (self->f60 && !FUN_00119690()) {
        if (self->f64) {
            char *s = FUN_00185588(self->f30, D_003F9960, 0);

            if (s) { {
                char buf[0x20];

                lib_memset(buf, 0, sizeof(buf));
                lib_strcpy(buf, s);
                if (!lib_strstr(buf, D_003F9968))
                    lib_strcat(buf, D_003F9968);
                self->f6C = lump_get_entry(buf, D_003E57B8, 1);
                self->f70 = lump_get_entry(buf, D_003E57C8, 1);
            } }
            if (self->f6C) {
                V3 pos = *(V3 *)vget(self, 0x8);

                self->f68 = FUN_001a4640(self->f6C, &pos, 1.0f);
                FUN_001a36b8(self->f68);
            }
        }
        self->f60 = 0;
    }
    if (!FUN_00181f50(self, (s32)(vflt(self, 0x28) + 750.0f)))
        return;
    if (self->f58) {
        char *o = (char *)self->f58;
        struct VE *e = (struct VE *)(self->f58->vt + 0x10);

        ((void (*)(void *))e->f)(o + e->d);
    }
    if (!(actor_get_flags(self) & 0x200)) {
        V3 lo;
        V3 hi;
        union { V3 t; V2 d; } u;
        union { V3 one; V3 v; } w;
        V3 one2;
        struct Self *list[0x20];
        s64 save;
        s32 i;
        f32 r;

        v3_set(&lo, 0.0f, 0.0f, 0.0f);
        v3_set(&hi, 0.0f, 0.0f, 0.0f);
        hi = *(V3 *)vget(self, 0x8);
        lo = hi;
        r = vflt(self, 0x28);
        v3_set(&w.one, 1.0f, 1.0f, 1.0f);
        v3_scale(&u.t, &w.one, r);
        v3_subfrom(&lo, &u.t);
        r = vflt(self, 0x28);
        v3_set(&one2, 1.0f, 1.0f, 1.0f);
        v3_scale(&u.t, &one2, r);
        v3_addto(&hi, &u.t);
        save = D_003F7D88.v;
        D_003F7D88.v = (actor_get_flags(self) & ((s64)0xF000 << 21)) | (((s64)0x8800 << 26) | 0x100);
        FUN_00182890(&lo, &hi, list, 0x20);
        D_003F7D88.v = save;
        for (i = 0; list[i]; i++) {
            struct Self *o = list[i];

            if (o != self) {
                u.d.x = 0.0f;
                u.d.y = 0.0f;
                if (actor_get_flags(o) & 0x200) {
                    if (!(actor_get_flags(o) & 0x40000000))
                        continue;
                    if (FUN_00185af8(o, self, &u.d)) {
                        struct VE *e = VENT(o, 0xD0);

                        ((void (*)(void *, s32, void *))e->f)((char *)o + e->d, 1, self);
                    }
                }
                if (actor_get_flags(self) & 0x2000) {
                    if (FUN_00185af8(o, self, &u.d))
                        push(o, self, &u.d, &w.v);
                } else {
                    if (FUN_001856a0(o, self, &u.d))
                        push(o, self, &u.d, &w.v);
                }
            }
        }
    }
}
