/* Golpe em area: caixa de 1500 ao redor do ator; manda 500 de dano aos objetos de dois nomes.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef struct { void *p; } Handle;
typedef struct Target {
    struct VEnt *vt;
    u8 pad4[0x28];
    char *name;
} Target;
typedef struct {
    struct VEnt *vt;
    u8 pad4[0x514 - 4];
    s32 state;
} Self;
typedef struct {
    Handle src;
    Handle dst;
    union {
        s32 raw;
        f32 f;
    } amount;
    s32 padC;
    s32 v[5];
    s32 kind;
} Msg;

extern char D_003E73E0[];
extern char D_003E73F8[];
extern char D_003E7328[];

extern void FUN_002caaf0(Self *, s32);
extern void FUN_002cae10(Self *, char *);
#ifdef __mips__
extern s32 actor_get_flags(void *);
#else
extern long long actor_get_flags(void *); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
extern void FUN_00188fd0(void *, s32);
#else
extern void FUN_00188fd0(void *, long long);
#endif
extern void FUN_00181bb8(s64 *);
extern void FUN_00182890(V3 *, V3 *, Target **, s32);
extern void FUN_00181bd0(void);
extern s32 lib_strcasecmp(char *, char *);
extern void handle_set(Handle *, void *);
extern void FUN_00380f70(Msg *, s32);

typedef V3 *(*PosFn)(void *);
typedef void (*MsgFn)(void *, Msg *);

#define VCALL(T, o, i) (((T)(o)->vt[i].fn)((char *)(o) + (o)->vt[i].delta))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void handle_init(Handle *h, void *p)
{
    h->p = 0;
    handle_set(h, p);
}

static inline void msg_set(Msg *m)
{
    m->kind = 1;
    m->amount.f = 500.0f;
}

static inline void hit(Target *t)
{
    Msg m;
    Msg *p = &m;

    handle_init(&p->src, t);
    handle_init(&m.dst, 0);
    m.amount.raw = 0;
    m.v[0] = 0;
    m.v[1] = 0;
    m.v[2] = 0;
    m.v[3] = 0;
    m.v[4] = 0;
    msg_set(p);
    ((MsgFn)t->vt[30].fn)((char *)t + t->vt[30].delta, p);
    FUN_00380f70(p, 2);
}

void FUN_002d6928(Self *self)
{
    if (self->state == 1) {
        V3 from;
        V3 to;
        V3 ext;
        V3 one;
        V3 one2;
        Target *list[32];
        Target *t;
        s64 color;
        s32 i;

        FUN_002caaf0(self, -1);
        FUN_002cae10(self, D_003E73E0);
        FUN_00188fd0(self, actor_get_flags(self) | 0x800000);
        v3_set(&from, 0.0f, 0.0f, 0.0f);
        v3_set(&to, 0.0f, 0.0f, 0.0f);
        to = *VCALL(PosFn, self, 1);
        from = to;
        v3_set(&one, 1.0f, 1.0f, 1.0f);
        v3_scale(&ext, &one, 1500.0f);
        from.x -= ext.x;
        from.y -= ext.y;
        from.z -= ext.z;
        v3_set(&one2, 1.0f, 1.0f, 1.0f);
        v3_scale(&ext, &one2, 1500.0f);
        to.x += ext.x;
        to.y += ext.y;
        to.z += ext.z;
        color = 0x40820200;
        FUN_00181bb8(&color);
        FUN_00182890(&from, &to, list, 32);
        FUN_00181bd0();
        for (i = 0; list[i] != 0; i++) {
            t = list[i];
            if (t != 0) {
                char *name = t->name;

                if (lib_strcasecmp(name, D_003E73F8) == 0)
                    hit(t);
                else if (lib_strcasecmp(name, D_003E7328) == 0)
                    hit(t);
            }
        }
    }
}
