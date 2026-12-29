#include "../include/function_names.h"
#include "../include/common.h"

/* ElectricShockwave: acerta uma vez cada ator tocado pelo anel. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Shock {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 radius;     /* 0x0C */
    f32 max;        /* 0x10 */
    void *hit[32];  /* 0x14 */
    s32 nhit;       /* 0x94 */
} Shock;

extern void FUN_00181bb8(s64 *);
extern void FUN_00182890(V3 *, V3 *, void **, s32);
extern void FUN_00181bd0(void);
extern void FUN_0011dd38(void *, f32, s32, s32, s32, s32, s32);
#ifdef __mips__
extern void FUN_00163408(void *, void *, f32, f32, s32, s32, s32, s32, s32);
#else
extern void FUN_00163408(f32, f32, void *, void *, s32, s32, s32, s32, s32);
#endif

static inline V3 *v3_fill(V3 *v, f32 k) { v->z = v->y = v->x = k; return v; }
static inline s32 seen(Shock *self, void *o)
{
    s32 i;
    s32 r = 0;

    for (i = 0; i < 32; i++) {
        if (o == self->hit[i]) {
            r = 1;
            break;
        }
    }
    return r;
}

void FUN_00138808(Shock *self)
{
    V3 pos;
    V3 lo;
    V3 hi;
    V3 one;
    V3 ext;
    V3 one2;
    void *list[32];
    s64 mask;
    s32 i;

    pos = *POS(handle_target(&self->h));
    v3_fill(&one, 1.0f);
    v3_scale(&hi, &one, self->radius);
    v3_sub(&lo, &pos, &hi);
    v3_fill(&one2, 1.0f);
    v3_scale(&ext, &one2, self->radius);
    v3_add(&hi, &pos, &ext);
    mask = ((s64)0xC902 << 22) | 0x200;
    FUN_00181bb8(&mask);
    FUN_00182890(&lo, &hi, list, 32);
    FUN_00181bd0();
    for (i = 0; list[i]; i++) {
        void *o = list[i];

        if (o && !seen(self, o) && o != handle_target(&self->h)) {
            if (POS(o)->z > pos.z + 24.0f)
                continue;
            if (POS(o)->z < pos.z - 24.0f)
                continue;
            FUN_0011dd38(o, 0.0f, 120, 0, 255, 100, 120);
#ifdef __mips__
            FUN_00163408(o, handle_target(&self->h), 150.0f, 150.0f, 0, 0, 0, 0, 0);
#else
            FUN_00163408(150.0f, 150.0f, o, handle_target(&self->h), 0, 0, 0, 0, 0);
#endif
            self->hit[self->nhit] = o;
            self->nhit++;
            if (self->nhit >= 32)
                self->nhit = 31;
        }
    }
}
