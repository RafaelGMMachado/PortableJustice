#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

/* Desenha o marcador no chão: sobe até o topo dos objetos próximos (no máximo 12) e emite o sprite. */

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { s32 a, b; } __attribute__((aligned(16))) Str;

typedef struct Ent {
    VEnt *vt;
    char pad04[0x28];
    const char *name;    /* 0x2C */
} Ent;

typedef struct Node {
    struct Node *next;
    char pad04[8];
    Ent *ent;            /* 0x0C */
} Node;

typedef struct List { Node *head; } __attribute__((aligned(16))) List;
typedef struct Mtx { f32 m[12]; } Mtx;
typedef struct Rect { s16 x, y, w, h; } Rect;

#define Y y
typedef struct Self {
    char pad00[0x58];
    s32 active;          /* 0x58 */
    s16 angle;           /* 0x5C */
    char pad5E[2];
    f32 scale;           /* 0x60 */
    V3 pos;              /* 0x64 */
    s32 f70;             /* 0x70 */
    char pad74[0x44];
    void *fB8;           /* 0xB8 */
    void *fBC;           /* 0xBC */
} Self;

extern Obj *D_003F7540;
extern void *D_003F7368;
asm(".extern D_003F7368, 16");
extern char D_003E8EF0[];
extern char D_003E8F00[];

extern void lib_memset(void *, s32, s32);
extern f32 FUN_001b59c8(void *, Self *);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
extern void gads_manager_create(void);
extern Str *string_key_make(Str *out, const char *key);
extern void FUN_00140fb0(Mtx *);
extern void FUN_001430c8(Mtx *, V3 *, s32, f32);
extern void FUN_00141bf0(Mtx *, s32, s32);
extern void FUN_00141618(Mtx *, Mtx *, Mtx *);
extern void FUN_00172608(Rect *);
extern void FUN_0017e9c8(s32);
extern void FUN_0017ea10(void);
extern void gs_send_registers(void *, void *, s32, V3 *, Mtx *, s32, s32, s32, s32);
extern void FUN_0017ea50(void);
extern void FUN_00172898(void);
extern void list_free_all(List *);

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

static inline s32 query(const char *table, const char *row, const char *col, Str *a, Str *b, Str *c)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;

    str_init(a, table);
    str_init(b, row);
    str_init(c, col);
    return ((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, b, c);
}

static inline V3 *vpos(Ent *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vheight(Ent *o)
{
    VEnt *e = &o->vt[7];

    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void search(V3 p, List *list)
{
    FUN_00322348(&p, 40.0f, 0, -1.0f, 0.0f, 0, list, 0, 0, 0, 0);
}

static inline void orient(Mtx *m, V3 p, s32 angle, f32 scale)
{
    FUN_001430c8(m, &p, angle, scale);
}

static inline void search2(V3 *q, V3 *p, List *list)
{
    *q = *p;
    FUN_00322348(q, 40.0f, 0, -1.0f, 0.0f, 0, list, 0, 0, 0, 0);
}
static inline void orient2(V3 *q, Mtx *m, V3 *p, s32 angle, f32 scale)
{
    *q = *p;
    FUN_001430c8(m, q, angle, scale);
}
static inline void flip_rect(Mtx *m, Mtx *flip, Rect *r, s32 f70)
{
    s32 y;

    lib_memset(flip, 0, sizeof(Mtx));
    FUN_00140fb0(flip);
    FUN_00141bf0(flip, 1, -0x8000);
    FUN_00141618(m, flip, m);
    y = 60; if (f70) y = -10;
    r->w = 0; r->h = 0; r->x = 60; r->y = Y;
    FUN_00172608(r);
}

typedef s32 Tx;
static inline void rect_set(Rect *r, Tx x, Tx y, Tx w, Tx h) { r->x = x; r->y = y; r->w = w; r->h = h; }
static inline void rect_set2(Rect *r, Tx x, Tx y, Tx w, Tx h) { r->w = w; r->h = h; r->x = x; r->y = y; }
static inline void rect_set3(Rect *r, Tx w, Tx h) { r->w = w; r->h = h; }
static inline void rect_set4(Rect *r, Tx x, Tx y) { r->x = x; r->y = y; }
static inline Rect rect_mk(Tx x, Tx y) { Rect r; r.w = 0; r.h = 0; r.x = x; r.y = y; return r; }
static inline f32 f_min(f32 a, f32 b) { return a < b ? a : b; }
static inline void f_max(f32 *a, f32 b) { if (*a > b) *a = b; }
static inline void f_max2(f32 *a, f32 b) { if (b < *a) *a = b; }
static inline void list_free(List *l) { list_free_all(l); }
void boss_Reticle_v24(Self *self)
{
    if (self->active != 0) {
        Mtx m;
        List list;
        union { V3 p; struct { Str a, b, c, d, e, f; } k; struct { Mtx flip; Rect r; } f; } u;
        s64 lock;

        lib_memset(&m, 0, sizeof(Mtx));
        self->pos.z = FUN_001b59c8(D_003F7368, self) + 12.0f;
        list.head = 0;
        lock = 0;
        FUN_00181bb8(&lock);
        { V3 *q = &u.p; *q = self->pos; FUN_00322348(q, 40.0f, 0, -1.0f, 0.0f, 0, &list, 0, 0, 0, 0); }
        FUN_00181bd0();
        {
            Node *n;

            for (n = list.head; n != 0; n = n->next) {
                s32 solid = 0;
                Ent *ent = n->ent;

                {
                    Obj *o = datamgr();
                    VEnt *e = &o->vt[16];
                    char *p = (char *)o + e->delta;
                    Str *a = &u.k.a, *b, *c;

                    str_init(a, D_003E8EF0);
                    b = &u.k.b;
                    str_init(b, ent->name);
                    c = &u.k.c;
                    str_init(c, D_003E8F00);
                    if (((s32 (*)(void *, Str *, Str *, Str *))e->fn)(p, a, b, c)) {
                        solid = query(D_003E8EF0, ent->name, D_003E8F00, &u.k.d, &u.k.e, &u.k.f) == 1;
                    }
                }
                if (solid) {
                    V3 *q = vpos(ent);
                    f32 h = vheight(ent);
                    f32 top = q->z + h + 12.0f;
                    if (self->pos.z < top) {
                        self->pos.z = top;
                    }
                }
            }
        }
        { f32 l = 12.0f; if (l < self->pos.z) self->pos.z = l; }

        FUN_00140fb0(&m);
        { V3 *q = &u.p; *q = self->pos; FUN_001430c8(&m, q, self->angle, self->scale); }
        { s32 y; s32 f70 = self->f70; lib_memset(&u.f.flip, 0, sizeof(Mtx)); FUN_00140fb0(&u.f.flip); FUN_00141bf0(&u.f.flip, 1, -0x8000); FUN_00141618(&m, &u.f.flip, &m);y = 60; if (self->f70) y = -10; (*(volatile Rect *)&u.f.r).w = 0; u.f.r.h = 0; (*(volatile Rect *)&u.f.r).x = 60; u.f.r.y = y; FUN_00172608(&u.f.r); }
        FUN_0017e9c8(0);
        FUN_0017ea10();
        {
            V3 p = self->pos;

            gs_send_registers(self->fBC, self->fB8, 4, &p, &m, 0, -1, 0, 0);
        }
        FUN_0017ea50();
        FUN_00172898();
        list_free(&list);
    }
}
