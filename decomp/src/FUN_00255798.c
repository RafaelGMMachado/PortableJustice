/* FUN_00255798: diz se o objeto ainda pode ser usado por `who`, consultando o banco de
 * dados do jogo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Clip { s32 a, b, c, who; } Clip;
typedef struct Self {
    VEnt *vt;
    char pad4[0x28];
    char *name;         /* 0x2C */
} Self;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;

extern Obj *D_003F7540;
extern char D_003E1508[];
extern char D_003E1518[];

extern u64 actor_get_flags(Self *);
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vflags(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 has_clip(Clip **p) {
    Clip *c = *p;
    s32 r = 0;

    if (c != 0)
        r = c->who != 0;
    return r;
}

static inline s32 other_clip(Clip **p, s32 who) {
    Clip *c = *p;
    s32 r = 0;

    if (c == 0 || c->who != who)
        r = 1;
    return r;
}

static inline Obj *datamgr(void) {
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void str_init(Str *s, const char *key) {
    string_key_make(s, key);
}

static inline s32 has(Self *self) {
    Obj *o = datamgr();
    VEnt *e = &o->vt[18];
    char *p = (char *)o + e->delta;
    Str a, sb;
    Str *b;

    str_init(&a, D_003E1508);
    b = &sb;
    str_init(b, self->name);
    return ((s32 (*)(void *, Str *, Str *))e->fn)(p, &a, b);
}

static inline s32 query(const char *row, const char *col) {
    Obj *o = datamgr();
    VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, D_003E1508);
    str_init(&b, row);
    str_init(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

s32 FUN_00255798(Self *self, s32 who) {
    if (!(actor_get_flags(self) & (u64)0x80000000u))
        return 0;
    if (!(vflags(vcall(self, 38), 4) & 4))
        return 0;
    if (has_clip((Clip **)vcall(vcall(self, 38), 6))) {
        if (who == 0)
            return 0;
        if (other_clip((Clip **)vcall(vcall(self, 38), 6), who))
            return 0;
    }
    if (has(self) && query(self->name, D_003E1518))
        return 0;
    return 1;
}
