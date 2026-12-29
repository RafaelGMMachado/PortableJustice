#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); } VEnt;
typedef struct { VEnt *vt; } Mgr;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef struct { f32 x, y, z; } V3;
typedef struct { void *p; } Handle;
typedef struct { u8 *p; s32 f4; u8 pad8[0x14]; u16 f1C; u8 pad1E[2]; } Slot;
typedef struct {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[2];
    Slot slot[1];
} Anim;

typedef struct Self {
    void *vt;
    u8 pad4[0x34];
    V3 pos;
    u8 pad44[0x1C];
    VEnt *sub_vt;
    u8 pad64[0xB4];
    Handle h;
    char name[0x20];
    Anim anim;
    f32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    u16 f17C;
} Self;

extern struct { Mgr *p; } D_003F7540;
extern s32 D_003F7368;
extern char D_003C2538[];
extern char D_003E5680[];
extern char D_003E5690[];
extern char D_003F9930[];
extern char D_003F9938[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern void Breakable_construct(Self *self, const char *name, V3 *pos, s32 a);
extern void handle_set(Handle *h, void *o);
extern void lib_sprintf(char *dst, const char *fmt, const char *a, const char *b);
extern void FUN_00181ce8(Self *self);
extern void FUN_00106570(Anim *a);
extern f32 FUN_001b5610(s32 g, V3 *pos, f32 r);

static inline void handle_init(Handle *h, void *o)
{
    h->p = 0;
    handle_set(h, o);
}

static inline Mgr *datamgr(void)
{
    if (D_003F7540.p == 0)
        gads_manager_create();
    return D_003F7540.p;
}

static inline void anim_init(Anim *a)
{
    Slot *s;
    s32 i;

    a->f0 = 0;
    s = a->slot;
    for (i = 0; i != -1; i--) {
        s->p = 0;
        s->f4 = 0;
        s->f1C = 0;
        s++;
    }
    a->f5 = 1;
}

static inline const char *query(const char *tab, const char *name, const char *key)
{
    Mgr *o = datamgr();
    VEnt *e = &o->vt[12];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    string_key_make(&a, tab);
    string_key_make(&b, name);
    string_key_make(&c, key);
    return ((const char *(*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

/* Construtor: base FUN_0026bb60, vetor de 1 elemento, nome formatado a partir do banco (nomes sao hipoteses). */
Self *SimpleAnimatedObject_construct_002a3e80(Self *self, const char *name, V3 *pos, s32 a)
{
    V3 tmp = *pos;
    const char *v;

    Breakable_construct(self, name, &tmp, a);
    self->vt = D_003C2538;
    handle_init(&self->h, 0);
    anim_init(&self->anim);
    self->f164 = 1.0f;
    self->f168 = 1;
    self->f16C = 1;
    self->f170 = 0;
    self->f174 = 1;
    self->f178 = 1;
    self->f17C = 0;
    v = query(D_003E5680, name, D_003E5690);
    if (v)
        lib_sprintf(self->name, D_003F9930, v, D_003F9938);
    FUN_00181ce8(self);
    FUN_00106570(&self->anim);
    {
        VEnt **sub = &self->sub_vt;
        VEnt *e = (VEnt *)((char *)*sub + 0x88);
        char *o = (char *)sub + e->delta;
        V3 p = self->pos;

        ((void (*)(void *, f32))e->fn)(o, FUN_001b5610(D_003F7368, &p, 10.0f));
    }
    return self;
}
