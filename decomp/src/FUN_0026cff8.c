#include "../include/function_names.h"
#include "../include/common.h"

/* Monta a mensagem de acerto, compara a prioridade de quem bateu com a do alvo (banco de dados do
 * jogo) e, se valer, envia o acerto. Nomes são hipóteses. */

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { s32 a, b; } __attribute__((aligned(16))) Str;
typedef struct { s32 v; } Flags;

typedef struct Self {
    VEnt *vt;
    char pad004[0x28];
    const char *name;    /* 0x2C */
    char pad030[0x60];
    char list90[0x14];   /* 0x90 */
    char listA4[0x68];   /* 0xA4 */
    s32 f10C;            /* 0x10C */
} Self;

typedef struct Msg {
    Self *src;
    s32 flags;
    void *who;
    s32 result;
    s32 f10;
} __attribute__((aligned(16))) Msg;

typedef struct Hit {
    void *src;
    void *dst;
    f32 amount;
    char pad0C[4];
    s32 v[4];
    s32 f20;
    s32 kind;
} Hit;

extern Obj *D_003F7540;
extern char D_003E3528[];
extern char D_003F9698[];

extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern void handle_set(void **, void *);
extern s64 actor_get_flags(Self *);
extern void StandardExternalForce_v4(void *, Msg *);
extern void StandardSlave_v2(void *, Msg *);
extern void FUN_00380f70(Hit *, s32);
extern void FUN_00394208(Msg *, s32);

static inline void *vcall(void *o, s32 i)
{
    VEnt *e = &((Obj *)o)->vt[i];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 i)
{
    VEnt *e = &((Obj *)o)->vt[i];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 i)
{
    VEnt *e = &((Obj *)o)->vt[i];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

static inline void str_init(Str *s, const char *key)
{
    string_key_make(s, key);
}

static inline s32 query(const char *table, const char *row, const char *col)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    Str a, b, c;

    str_init(&a, table);
    str_init(&b, row);
    str_init(&c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, &a, &b, &c);
}

static inline void msg_init(Msg *m, Self *self, Flags flags, void *who)
{
    m->src = self;
    m->flags = flags.v;
    m->who = 0;
    handle_set(&m->who, who);
    m->result = 0;
    m->f10 = self->f10C;
}

static inline void hit_init(Hit *h, Self *self)
{
    h->src = 0;
    handle_set(&h->src, self);
    h->dst = 0;
    handle_set(&h->dst, 0);
    h->amount = 0.0f;
    h->v[0] = 0;
    h->v[1] = 0;
    h->v[2] = 0;
    h->v[3] = 0;
    h->f20 = 0;
    h->kind = 1;
}

static inline void send(Self *self, Msg *m)
{
    Hit h;
    VEnt *e;

    hit_init(&h, self);
    h.amount = vfloat(vcall(self, 41), 9);
    e = &self->vt[30];
    ((void (*)(void *, Hit *))e->fn)((char *)self + e->delta, &h);
    StandardSlave_v2(self->list90, m);
    FUN_00380f70(&h, 2);
}

void Breakable_v26(Self *self, Flags flags, Self *who)
{
    Msg msg;
    s32 force;

    msg_init(&msg, self, flags, who);
    StandardExternalForce_v4(self->listA4, &msg);
    if (msg.result != 0 || vint(vcall(self, 38), 9) != 0) {
        force = 0;
        if (who != 0) {
            s32 diff = vint(self, 9) - vint(who, 9);
            s32 mine = query(D_003E3528, self->name, D_003F9698);
            s32 other = 0;
            {
                Obj *o = datamgr();
                VEnt *e = &o->vt[15];
                char *p = (char *)o + e->delta;
                Str sa, sb, sc;
                Str *a = &sa, *b, *c;

                str_init(a, D_003E3528);
                b = &sb;
                str_init(b, who->name);
                c = &sc;
                str_init(c, D_003F9698);
                if (((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, b, c)) {
                    other = query(D_003E3528, who->name, D_003F9698);
                }
            }
            if (diff < 0 || (diff == 0 && mine != 0 && other == 0)) {
                force = 1;
            }
        }
        if (!(flags.v & 2) || (who != 0 && !(actor_get_flags(who) & 0x100000000LL)) || force) {
            send(self, &msg);
        }
    }
    FUN_00394208(&msg, 2);
}
