/* FUN_001dbc58: procura, em volta de pos, um objeto do cenario que o personagem possa usar (nome no banco
 * D_003F7540) e devolve o ponto de chegada (outPos) e a direcao (outDir). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Key { s32 a, b; } Key;
struct VE { s16 d; s16 i; void *f; };
typedef struct Ray2 { V2 pos, dir; } Ray2;
typedef struct Obb2 { V2 pos, half, axis[2]; f32 r; } Obb2;

/* objeto do cenario ou personagem */
struct Ent {
    char *vt;               /* 0x000 */
    s16 ang;                /* 0x004 */
    char p6[0x12];
    V2 half;                /* 0x018 */
    char p20[0xC];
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
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_001457f8(Ray2 *, Obb2 *, f32 *, V2 *, V2 *);
extern void gads_manager_create(void);
extern void list_free_all(List *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern s64 actor_get_flags(void *);
extern Key *string_key_make(Key *, char *);
extern s32 FUN_001ccca8(s32);
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
extern s32 lib_strcasecmp(char *, char *);

asm(".extern D_003F88A8, 8");
extern char *D_003F7540;
extern char D_003D85C8[], D_003D8650[], D_003F88A8[8], D_003F88B0[];

static inline void v2set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v2ref(V2 *v, f32 *x, f32 *y) { v2set(v, *x, *y); }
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
static inline f32 v2dist(V2 *a, V2 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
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
    string_key_make(a, D_003D8650);
    string_key_make(b, name);
    string_key_make(c, field);
    return ((PFM)e->f)(s, a, b, c);
}
static inline void obb_set(Obb2 *b, V2 *pos, V2 *half, s16 ang, f32 r, V2 *t)
{
    f32 s, c;

    b->pos = *pos;
    b->half = *half;
    b->r = r;
    c = FUN_00142c98(ang);
    s = FUN_00142d50(ang);
    v2set(t, -s, c);
    b->axis[0] = *t;
    v2set(t, c, s);
    b->axis[1] = *t;
}

struct Ent *FUN_001dbc58(struct Self *self, BYREF_PARAM(V3, pos), s16 ang, V3 *outPos, V3 *outDir)
{ BYREF_LOCAL(V3, pos)
    List list;
    V2 me;
    Key k30, k40, k50;
    union {
        struct { Key a, pa, b, pb, c, pc, d, pd, e, pe, f, pf; } k;
        struct { V3 d; s32 pad; V3 m; } s;
        struct {
            V2 nrm, p0, pt, p1;
            Ray2 ray;
            V2 t90, p2, tA0, p3, tB0, p4;
            Obb2 obb;
            s32 p5[3];
            V2 tF0, p6;
        } b;
    } u;
    s64 mask;
    f32 tOut;
    Node *n;

    if (vint(vget(self->obj, 0x128), 0x38))
        return 0;
    if (self->obj->f3DC)
        return 0;

    list.head = 0;
    if (FUN_001ccca8(self->obj->f368))
        mask = (s64)0x8000 << 19;
    else
        mask = 0;
    FUN_00181bb8(&mask);
    FUN_00322300(&pos, ang, 0, &list, 0, 1, 48.0f, 120.0f, 0.0f);
    FUN_00181bd0();
    v2ref(&me, &POS(self->obj)->x, &POS(self->obj)->y);

    for (n = list.head; n; n = n->next) {
        struct Ent *w = n->obj;
        s32 ok;
        s32 locked;

        if (POS(w)->z + 18.0f < POS(self->obj)->z)
            continue;
        if (POS(w)->z - 18.0f > POS(self->obj)->z)
            continue;

        ok = 0;
        {
            char *s = get_db();
            struct VE *e = VENT(s, 0x80);

            s += e->d;
            string_key_make(&k30, D_003D8650);
            string_key_make(&k40, w->name);
            string_key_make(&k50, D_003F88A8);
            if (((PFM)e->f)(s, &k30, &k40, &k50))
                ok = db_int(&u.k.a, &u.k.b, &u.k.c, w->name, D_003F88A8) == 1;
        }
        if (!ok)
            continue;

        locked = 0;
        {
            char *s = get_db();
            struct VE *e = VENT(s, 0x80);

            s += e->d;
            string_key_make(&u.k.a, D_003D8650);
            string_key_make(&u.k.b, w->name);
            string_key_make(&u.k.c, D_003F88B0);
            if (((PFM)e->f)(s, &u.k.a, &u.k.b, &u.k.c))
                locked = db_int(&u.k.d, &u.k.e, &u.k.f, w->name, D_003F88B0) > self->obj->f498;
        }
        if (locked)
            continue;
        if (!(actor_get_flags(w) & ((s64)0x8000 << 16)))
            continue;
        if ((vint(vget(w, 0x130), 0x20) ^ 1) & 1)
            continue;
        if (vint(vget(w, 0x130), 0x50))
            continue;
        if (vint(vget(w, 0x128), 0x38))
            continue;
        if (FUN_001ccca8(self->obj->f368) && !lib_strcasecmp(w->name, D_003D85C8))
            continue;

        if (outPos && outDir) {
            if (!(actor_get_flags(w) & 0x2000) || RADIUS(w) < 36.0f) {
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
            } else {
                f32 r;

                v2set(&u.b.nrm, 0.0f, 0.0f);
                v2set(&u.b.pt, 0.0f, 0.0f);
                v2set(&u.b.t90, pos.x, pos.y);
                v2set(&u.b.tA0, POS(w)->x - pos.x, POS(w)->y - pos.y);
                u.b.ray.pos = u.b.t90;
                u.b.ray.dir = u.b.tA0;
                v2ref(&u.b.tB0, &POS(w)->x, &POS(w)->y);
                r = RADIUS(w);
                obb_set(&u.b.obb, &u.b.tB0, &w->half, w->ang, r, &u.b.tF0);
                if (!FUN_001457f8(&u.b.ray, &u.b.obb, &tOut, &u.b.nrm, &u.b.pt))
                    break;
                if (!(v2dist(&u.b.pt, &me) < 70.0f))
                    break;
                outPos->x = u.b.pt.x;
                outPos->y = u.b.pt.y;
                outPos->z = POS(w)->z;
                v3set(outDir, u.b.nrm.x, u.b.nrm.y, 0.0f);
                v3norm(outDir);
            }
        }
        list_free(&list);
        return w;
    }
    list_free(&list);
    return 0;
}
