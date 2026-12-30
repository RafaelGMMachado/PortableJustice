/* FUN_001e3830: avalia o que existe entre um personagem e seu alvo: distancias, o que foi achado em volta do
 * personagem (inimigos, objetos que da para pegar) e quantos de cada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 name; s32 hash; s32 pad[2]; } Key;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Any { VEnt *vt; } Any;

typedef struct Ent {
    VEnt *vt;           /* 0x000 */
    char p4[0x28];
    char *name;         /* 0x02C */
    char p30[0x184];
    struct Ref *ref1B4; /* 0x1B4 */
    char p1B8[0x2E0];
    s8 f498;            /* 0x498 */
} Ent;
typedef struct Ref { struct Ref *next; char p4[8]; Ent *w; } Ref;
typedef struct Handle { Ref *ref; } Handle;
/* handle e lista locais: o objeto ocupa 16 bytes na pilha */
typedef struct HandleL { Handle h; s32 pad[3]; } HandleL;

typedef struct Self {
    V3 pos;             /* 0x00 */
    V3 tgt;             /* 0x0C */
    V3 dir;             /* 0x18 */
    Handle l24;         /* 0x24 */
    Handle l28;         /* 0x28 */
    Handle h2C;         /* 0x2C */
    Handle h30;         /* 0x30 */
    Handle h34;         /* 0x34 */
    Handle h38;         /* 0x38 */
    Handle h3C;         /* 0x3C */
    f32 d40, d44, d48, d4C, d50;
    s32 n54, n58, n5C;
    s32 k60[2], k68[2], k70[2], k78[2];
} Self;

extern f32 sqrtf(f32);
extern void gads_manager_create(void);
extern void list_free_all(Handle *);
extern void *FUN_00174bc8(Handle *, void *, Ent *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern f32 FUN_00185d20(Ent *, Ent *);
extern s64 actor_get_flags(Ent *);
extern Key *string_key_make(Key *, char *);
extern void FUN_001e3798(Self *);
extern void handle_set(Handle *, Ent *);
extern Ent *handle_target(Handle *);
extern void FUN_00322300(V3 *, s32, TargetMask, Handle *, s32, s32, f32, f32, f32);
extern Any *D_003F7540;

static inline V3 *vpos(void *o) { VEnt *e = &((Any *)o)->vt[1]; return ((V3 *(*)(void *))e->fn)((char *)o + e->delta); }
static inline s32 vint(void *o, s32 n) { VEnt *e = &((Any *)o)->vt[n]; return ((s32 (*)(void *))e->fn)((char *)o + e->delta); }
static inline void *vptr(void *o, s32 n) { VEnt *e = &((Any *)o)->vt[n]; return ((void *(*)(void *))e->fn)((char *)o + e->delta); }

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }
static inline f32 v3len2(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y); }

static inline Ent *get(Handle *h) { return handle_target(h); }
static inline void hset(Handle *h, Ent *o) { handle_set(h, o); }
static inline void hinit(Handle *h, Ent *o) { h->ref = 0; handle_set(h, o); }
static inline void hfree(Handle *h) { list_free_all(h); }
static inline s32 isnull(Handle *h) { s32 r = 0; if (h->ref == 0 || h->ref->w == 0) r = 1; return r; }
static inline s32 differ(Handle *a, Handle *b)
{
    s32 r = 0;

    if ((a->ref && !b->ref) || (!a->ref && b->ref) || (a->ref && b->ref && a->ref->w != b->ref->w))
        r = 1;
    return r;
}
#define push(l, h) FUN_00174bc8(l, (char *)get(h) + 0x20, get(h))

static inline Any *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}
/* entrada 7 do banco: (chave, chave do objeto, saida, contador) */
#define QUERY(k, out) ({ \
    char *s_ = (char *)get_db(); \
    VEnt *e_ = &((Any *)s_)->vt[7]; \
    s_ += e_->delta; \
    FUN_001a74d8(k, get(H)->name); \
    ((s32 (*)(void *, s32 *, Key *, s32 *, s32 *))e_->fn)(s_, self->k60, k, out, &cnt); })

#define H (&fr.u20.h.h)

void FUN_001e3830(Self *self, Ent *a, Ent *b, BYREF_PARAM(V3, to))
{ BYREF_LOCAL(V3, to)
    /* blocos irmaos dividem a pilha; o deslocamento de cada slot e o do original */
    struct {
        union { V3 d; HandleL list; s32 pad[4]; } u10;
        union { V3 p; HandleL h; s32 pad[4]; } u20;
        union { V3 d; Key k; } u30;
        Key k40;
        union { V3 d; s32 pad[4]; } u50;
        Key k60;
        V3 d70;
    } fr;
    Ref *n;

    FUN_001e3798(self);
    self->pos = *vpos(a);
    self->tgt = *vpos(b);
    v3sub(&fr.u10.d, &self->tgt, &self->pos);
    self->dir = fr.u10.d;
    self->d40 = v3len(&self->dir);
    self->d4C = FUN_00185d20(a, b);
    v3sub(&fr.u10.d, &to, &self->pos);
    self->d50 = v3len2(&fr.u10.d);
    {
        s64 mask = (s64)0xAC008001 << 8;
        fr.u10.list.h.ref = 0;
        FUN_00181bb8(&mask);
        fr.u20.p = self->pos;
        FUN_00322300(&fr.u20.p, vint(a, 3), 0, &fr.u10.list.h, 0, 0, 600.0f, -1.0f, 0.0f);
        FUN_00181bd0();
    }
    if (a->ref1B4)
        handle_set(&self->h34, a->ref1B4->w);
    if (b->ref1B4)
        handle_set(&self->h38, b->ref1B4->w);
    n = fr.u10.list.h.ref;
    while (n) {
        hinit(H, n->w);
        if (actor_get_flags(get(H)) & 0x200) {
            if ((actor_get_flags(get(H)) & 0x40000000) && (actor_get_flags(get(H)) & ((s64)0x8000 << 21))) {
                if (isnull(&self->h3C))
                    hset(&self->h3C, get(H));
                self->n5C++;
            }
            n = n->next;
            hfree(H);
            continue;
        }
        if ((actor_get_flags(get(H)) & ((s64)0x8000 << 21)) && differ(&self->h34, H)) {
            if (!(actor_get_flags(get(H)) & 0x40000000)) {
                if (isnull(&self->h2C)) {
                    v3sub(&fr.u30.d, vpos(get(H)), &self->pos);
                    self->d48 = v3len(&fr.u30.d);
                    hset(&self->h2C, get(H));
                } else {
                    push(&self->l28, H);
                    self->n58++;
                }
            }
        } else {
            if (isnull(&self->h30)) {
                s32 cnt = 0;
                if (QUERY(&fr.u30.k, self->k70)) {
                    if (cnt == 1) {
                        if (QUERY(&fr.k40, self->k68) && a->f498 >= cnt
                            && (actor_get_flags(get(H)) & ((s64)0x8000 << 16))
                            && (vint(vptr(get(H), 38), 4) & 1)
                            && !vint(vptr(get(H), 38), 10)) {
                            v3sub(&fr.u50.d, vpos(get(H)), &self->pos);
                            self->d44 = v3len(&fr.u50.d);
                            hset(&self->h30, get(H));
                        }
                    }
                } else {
                    if (QUERY(&fr.k40, self->k78) && cnt == 1) {
                        if (QUERY(&fr.k60, self->k68) && a->f498 >= cnt
                            && (vint(vptr(get(H), 38), 4) & 1)
                            && !vint(vptr(get(H), 38), 10)) {
                            v3sub(&fr.d70, vpos(get(H)), &self->pos);
                            self->d44 = v3len(&fr.d70);
                            hset(&self->h30, get(H));
                        }
                    }
                }
                if (isnull(&self->h30)) {
                    push(&self->l24, H);
                    self->n54++;
                }
            } else {
                push(&self->l24, H);
                self->n54++;
            }
        }
        n = n->next;
        hfree(H);
    }
    hfree(&fr.u10.list.h);
}
