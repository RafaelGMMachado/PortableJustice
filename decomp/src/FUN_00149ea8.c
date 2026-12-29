/* FUN_00149ea8: construtor de um objeto de cena: base, ponto acima, luz e parametros por nome.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Handle { void *n; } Handle;

typedef struct Light {
    void *next;         /* 0x00 */
    void *prev;         /* 0x04 */
    s8 f8;
    s8 f9;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 pad1A;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
} Light;

typedef struct Self {
    const void *vt;     /* 0x000 */
    char p4[4];
    f32 f8;             /* 0x008 */
    char pC[0x2C];
    V3 pos;             /* 0x038 */
    char p44[0x1C];
    f32 f60;            /* 0x060 */
    char p64[0x14];
    s8 f78;
    s8 f79;
    s8 f7A;
    s8 f7B;
    s8 f7C;
    char p7D[0xF];
    Light light;        /* 0x08C */
    V3 top;             /* 0x0BC */
    char pC8[0x3EC];
    Handle h;           /* 0x4B4 */
} Self;

extern const char D_003B5808[];
extern const char D_003F73B8[];
extern const char D_003CBB98[];
extern const char D_003CBBA8[];
extern const char D_003F73C0[];
extern const char D_003F73C8[];
extern const char D_003F73D0[];

extern void GameObject_construct_00188550(Self *, s32, V3 *, s32);
extern void FUN_00173128(Light *);
extern void FUN_00173278(Light *);
extern void handle_set(Handle *, void *);
extern s32 FUN_001889d8(Self *, const char *, s32);
extern s32 FUN_00188b10(Self *, const char *, s32);
extern void FUN_0014a200(Self *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

/* so ordem: a copia do ponto fica logo depois de f9 para o escalonador casar */
static inline void light_init(Light *l, V3 *dst, V3 *src)
{
    l->f9 = 0;
    *dst = *src;
    l->fC = 128;
    l->f10 = -16;
    l->f1C = 120.0f;
    l->f2C = 0;
    l->f14 = 128;
    l->f20 = 1.0f / 14400.0f;
    l->f18 = -16;
    l->fA = 255;
    l->fE = 0;
    l->f24 = 120.0f;
    l->f16 = 0;
    l->f28 = 1.0f / 14400.0f;
    l->f8 = 0;
    l->f12 = 255;
    l->next = 0;
    l->prev = 0;
    FUN_00173128(l);
}

static inline void handle_init(Handle *h)
{
    h->n = 0;
    handle_set(h, 0);
}

Self *StaticFire_construct_00149ea8(Self *self, V3 *at, s32 yaw, s32 props)
{
    V3 p = *at;
    V3 t;
    V3 up;

    GameObject_construct_00188550(self, 0, &p, props);
    self->vt = D_003B5808;
    v3_set(&up, 0.0f, 0.0f, 36.0f);
    v3_add(&t, &self->pos, &up);
    v3_set(&self->top, 0.0f, 0.0f, 0.0f);
    light_init(&self->light, &self->top, &t);
    handle_init(&self->h);
    handle_set(&self->h, 0);
    if (FUN_001889d8(self, D_003F73B8, 0))
        self->f7B = FUN_00188b10(self, D_003F73B8, 0);
    else
        self->f7B = 0;
    if (FUN_001889d8(self, D_003CBB98, 0))
        self->f7C = FUN_00188b10(self, D_003CBB98, 0);
    else
        self->f7C = 0;
    FUN_0014a200(self);
    if (FUN_001889d8(self, D_003CBBA8, 0))
        self->f78 = FUN_00188b10(self, D_003CBBA8, 0);
    if (FUN_001889d8(self, D_003F73C0, 0))
        self->f8 = FUN_00188b10(self, D_003F73C0, 0);
    if (FUN_001889d8(self, D_003F73C8, 0))
        self->f60 = FUN_00188b10(self, D_003F73C8, 0);
    if (FUN_001889d8(self, D_003F73D0, 0))
        self->f7A = FUN_00188b10(self, D_003F73D0, 0);
    else
        self->f7A = 1;
    if (!self->f7A)
        FUN_00173278(&self->light);
    return self;
}
