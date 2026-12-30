/* FUN_001dd478: procura, em volta de pos, um objeto que o personagem possa agarrar e girar ("swingable" no banco
 * D_003F7540, com peso ate a forca dele) e devolve o ponto de chegada (outPos) e a direcao (outDir). Nomes sao
 * hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 a, b; } Key;
struct VE { s16 d; s16 i; void *f; };

/* objeto do cenario ou personagem */
struct Ent {
    char *vt;               /* 0x000 */
    char p4[0x28];
    char *name;             /* 0x02C */
    char p30[0x338];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xB8];
    s8 f498;                /* 0x498 */
};
struct Self { struct Ent *obj; };
typedef struct Node { struct Node *next; char p4[8]; struct Ent *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFM)(void *, Key *, Key *, Key *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))
#define RADIUS(o) vflt(o, 0x28)

extern f32 sqrtf(f32);
extern void gads_manager_create(void);
extern void list_free_all(List *);
extern Key *string_key_make(Key *, char *);
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);

asm(".extern D_003F88B8, 8");
extern char *D_003F7540;
extern char D_003D86E0[], D_003D86F0[], D_003F88B8[8];

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3norm(V3 *v)
{
    f32 k = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= k;
    v->y *= k;
    v->z *= k;
}
static inline void list_free(List *l) { list_free_all(l); }
static inline char *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}
/* valor inteiro do campo no banco */
static inline s32 db_int(Key *a, Key *b, Key *c, char *name, char *field)
{
    char *s = get_db();
    struct VE *e = VENT(s, 0x58);

    s += e->d;
    string_key_make(a, D_003D86E0);
    string_key_make(b, name);
    string_key_make(c, field);
    return ((PFM)e->f)(s, a, b, c);
}
struct Ent *FUN_001dd478(struct Self *self, BYREF_PARAM(V3, pos), s16 ang, V3 *outPos, V3 *outDir)
{ BYREF_LOCAL(V3, pos)
    List list;
    Key k20, k30, k40;
    union {
        struct { Key a, pa, b, pb, c, pc, d, pd, e, pe, f, pf; } k;
        struct { V3 d; s32 pad; V3 m; } s;
    } u;
    Node *n;

    if (vint(vget(self->obj, 0x128), 0x38))
        return 0;
    if (self->obj->f3DC)
        return 0;

    list.head = 0;
    FUN_00322300(&pos, ang, 0, &list, 0, 1, 48.0f, 120.0f, 0.0f);

    for (n = list.head; n; n = n->next) {
        struct Ent *w = n->obj;
        s32 ok;
        s32 heavy;

        if (POS(w)->z + 12.0f < POS(self->obj)->z)
            continue;
        if (POS(w)->z - 12.0f > POS(self->obj)->z)
            continue;

        ok = 0;
        {
            char *s = get_db();
            struct VE *e = VENT(s, 0x80);

            s += e->d;
            string_key_make(&k20, D_003D86E0);
            string_key_make(&k30, w->name);
            string_key_make(&k40, D_003D86F0);
            if (((PFM)e->f)(s, &k20, &k30, &k40))
                ok = db_int(&u.k.a, &u.k.b, &u.k.c, w->name, D_003D86F0) == 1;
        }
        if (!ok)
            continue;

        heavy = 0;
        {
            char *s = get_db();
            struct VE *e = VENT(s, 0x80);

            s += e->d;
            string_key_make(&u.k.a, D_003D86E0);
            string_key_make(&u.k.b, w->name);
            string_key_make(&u.k.c, D_003F88B8);
            if (((PFM)e->f)(s, &u.k.a, &u.k.b, &u.k.c))
                heavy = db_int(&u.k.d, &u.k.e, &u.k.f, w->name, D_003F88B8) > self->obj->f498;
        }
        if (heavy)
            continue;
        if ((vint(vget(w, 0x130), 0x20) ^ 1) & 1)
            continue;
        if (vint(vget(w, 0x130), 0x50))
            continue;

        if (outPos && outDir) {
            V3 *p;
            f32 r;

            v3sub(&u.s.d, &pos, POS(w));
            *outDir = u.s.d;
            v3norm(outDir);
            p = POS(w);
            r = RADIUS(w);
            v3scale(&u.s.m, outDir, r);
            v3add(&u.s.d, p, &u.s.m);
            *outPos = u.s.d;
        }
        list_free(&list);
        return w;
    }
    list_free(&list);
    return 0;
}
