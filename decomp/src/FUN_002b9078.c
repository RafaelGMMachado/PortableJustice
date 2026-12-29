/* Prende o efeito ao ator: monta a matriz no osso, compoe com a propria e posiciona o emissor.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { f32 m[3][3]; V3 pos; } Mat;
typedef struct Res { u8 pad0[0xC]; s32 loaded; } Res;
typedef struct Handle { Res *p; } Handle;
typedef struct Self {
    char *vt;
    Handle h;
    s32 on;
} Self;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFVP)(void *, void *);
typedef void (*PFVH)(void *, s16);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *vp(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vi(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline void vset(void *o, s32 off, void *a) { VE *e = VENT(o, off); ((PFVP)e->f)((char *)o + e->d, a); }

extern void *handle_target(Handle *);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_00142640(V3 *, Mat *, V3 *);
#ifdef __mips__
extern void FUN_0017e048(void *, V3 *, s32, void *, void *, Mat *, f32);
#else
extern void FUN_0017e048(void *, V3 *, s32, void *, f32, void *, Mat *);
#endif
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void mat_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }
static inline s32 valid(Handle *h)
{
    s32 r = 0;

    if (h->p != 0)
        r = h->p->loaded != 0;
    return r;
}

void StandardMaster_v5(Self *self, void *actor)
{
    self->on = 0;
    if (valid(&self->h)) {
        Mat m;
        V3 pos;
        Mat r;
        Mat w;
        void *model;
        s32 angle;
        void *bone;

        mat_zero(&m);
        model = vp(vp(actor, 0x138), 0x10);
        pos = *(V3 *)vp(actor, 0x8);
        angle = vi(actor, 0x18);
        bone = vp(vp(vp(actor, 0x120), 0x40), 0x58);
#ifdef __mips__
        FUN_0017e048(model, &pos, angle, bone, vp(vp(actor, 0x128), 0x48), &m, 1.0f);
#else
        FUN_0017e048(model, &pos, angle, bone, 1.0f, vp(vp(actor, 0x128), 0x48), &m);
#endif
        mat_zero(&r);
        {
            VE *e = VENT(self, 0x58);

            ((PFVP)e->f)((char *)self + e->d, &r);
        }
        mat_zero(&w);
        FUN_00141618(&w, &r, &m);
        v3_set(&pos, 0.0f, 0.0f, 0.0f);
        FUN_00142640(&pos, &w, &pos);
        vset(handle_target(&self->h), 0x10, &pos);
        v3_set(&w.pos, 0.0f, 0.0f, 0.0f);
        vset(self, 0x50, &w);
        FUN_00188fd0(handle_target(&self->h), actor_get_flags(handle_target(&self->h)) & ~0x200);
        {
            void *o = handle_target(&self->h);
            VE *e = VENT(o, 0x20);

            ((PFVH)e->f)((char *)o + e->d, vi(actor, 0x18) - 0x7FFF);
        }
        if (vi(vp(handle_target(&self->h), 0x130), 0x50)) {
            void *q = vp(handle_target(&self->h), 0x130);
            VE *e = VENT(q, 0x40);

            ((PFVP)e->f)((char *)q + e->d, handle_target(&self->h));
        }
    }
}
