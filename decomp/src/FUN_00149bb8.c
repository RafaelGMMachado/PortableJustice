#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

/* Emissor embutido no objeto (registrado numa lista pelo FUN_00173128). */
typedef struct {
    void *next;
    void *prev;
    u8 f8;
    u8 f9;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    char pad1A[2];
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    V3 pos;
} Emissor;

typedef struct { void *fn0; void *(*tipo)(void); } Tabela;

extern Tabela D_003B5808[];

extern void GameObject_construct_00188550(void *self, s32 a, V3 *pos, s32 b);
extern void FUN_00173128(Emissor *e);
extern void FUN_00173278(Emissor *e);
extern void handle_set(void *handle, char *nome);
extern void FUN_0014a200(void *self);
extern void FUN_00182890(V3 *min, V3 *max, void **lista, s32 n);
extern void *StaticFire_type(void);
extern s32 lib_type_info_equal(void *a, void *b);

static inline void v3_set(V3 *o, f32 x, f32 y, f32 z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void v3_add(V3 *o, const V3 *a, const V3 *b)
{
    v3_set(o, a->x + b->x, a->y + b->y, a->z + b->z);
}

/* vt: a vtable do dono; o asm vazio so prolonga a vida dela (desempate do sched1) e nao gera instrucao. */
static inline void emissor_ctor(Emissor *e, V3 *p, Tabela *vt)
{
    v3_set(&e->pos, 0.0f, 0.0f, 0.0f);
    asm("" : "=m"(e->f8) : "r"(vt), "m"(p->x));
    e->f9 = 0;
    e->pos = *p;
    e->f1C = 120.0f;
    e->f24 = 120.0f;
    e->f20 = 0.000069444446f;
    e->f28 = 0.000069444446f;
    e->f2C = 1.0f;
    e->fA = 0xFF;
    e->f12 = 0xFF;
    e->fC = 0x80;
    e->f14 = 0x80;
    e->fE = 0;
    e->f10 = 0;
    e->f16 = 0;
    e->f18 = 0;
    e->f8 = 0;
    e->next = 0;
    e->prev = 0;
    FUN_00173128(e);
}

/* Construtor de um efeito de area: posiciona, liga o emissor e, se houver 4 ou
 * mais objetos num cubo de 60 de lado, reduz a duracao pela metade. */
char *StaticFire_construct_00149bb8(char *self, const V3 *pos, s32 tempo, char *nome, s32 jaLigado,
                   f32 escala, f32 fator)
{
    V3 p;
    V3 r;
    V3 off;
    void *lista[128];
    V3 min;
    V3 max;
    V3 *c;
    Tabela *vt;
    Emissor *em = (Emissor *)(self + 0x8C);
    void *h = self + 0x4B4;
    void *o;
    void *t;
    s32 n;
    s32 i;

    p = *pos;
    GameObject_construct_00188550(self, 0, &p, 0);
    v3_set(&off, 0.0f, 0.0f, 36.0f);
    v3_add(&r, &p, &off);
    vt = D_003B5808;
    *(Tabela **)self = vt;
    emissor_ctor(em, &r, vt);
    *(void **)(self + 0x4B4) = 0;
    handle_set(h, 0);
    *(u8 *)(self + 0x7B) = 0;
    *(u8 *)(self + 0x7C) = 0;
    FUN_0014a200(self);
    *(s32 *)(self + 0x88) = tempo;
    *(f32 *)(self + 0x5C) = escala;
    *(f32 *)(self + 0x74) *= fator;
    handle_set(h, nome);
    *(u8 *)(self + 0x7A) = 1;
    if (jaLigado) {
        FUN_00173278(em);
    }
    c = (V3 *)(self + 0x38);
    v3_set(&min, c->x - 30.0f, c->y - 30.0f, c->z - 30.0f);
    v3_set(&max, c->x + 30.0f, c->y + 30.0f, c->z + 30.0f);
    FUN_00182890(&min, &max, lista, 0x80);
    n = 0;
    for (i = 0; lista[i] != 0; i++) {
        if (lista[i] != self) {
            if (!jaLigado) {
                t = (*(Tabela **)lista[i])->tipo();
                if (lib_type_info_equal(t, StaticFire_type())) {
                    FUN_00173278((Emissor *)((char *)lista[i] + 0x8C));
                }
            }
            n++;
        }
    }
    if (n >= 4) {
        *(s32 *)(self + 0x88) /= 2;
    }
    return self;
}
