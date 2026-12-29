#include "../include/function_names.h"
#include "../include/common.h"

/* Power::EffectMirrorImage: cor cinza no corpo e escala que volta a 1.0 em 10 quadros. Nomes sao hipoteses. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })

typedef struct H { void *p; } H;
typedef struct Mirror {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    s32 end;        /* 0x0C */
} Mirror;

extern s32 D_003F736C;
extern void *handle_target(H *);

void Power_EffectMirrorImage_v1(Mirror *self)
{
    VC1(void, VC(void *, handle_target(&self->h), 0x138), 0x58, u32, 0xC84B4B4B);
    if (self->end - D_003F736C < 10)
        VC1(void, handle_target(&self->h), 0x80, f32,
            (f32)(10 - (self->end - D_003F736C)) / 10.0f * 0.2f + 1.0f);
}
