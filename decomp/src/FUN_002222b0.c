/* FUN_002222b0: desenha as copias do SpellMirrorImage, viradas ao contrario do dono. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

typedef struct Handle { void *p; } Handle;

typedef struct Star {
    V3 pos;                 /* 0x00 */
    void *tex;              /* 0x0C */
    f32 dz;                 /* 0x10 */
} Star;

/* SpellMirrorImage (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x004 */
    s32 level;              /* 0x008 */
    Def *def;               /* 0x00C */
    Owner *obj;             /* 0x010 */
    char p14[0x24 - 0x14];
    s32 f24;                /* 0x024 */
    s32 f28;
    VE *vt;                 /* 0x02C */
    s32 state;              /* 0x030 */
    s32 time;               /* 0x034 */
    V3 pos[4];              /* 0x038: lugar de cada copia */
    s32 n;                  /* 0x068 */
    Star star[10];          /* 0x06C */
    Handle h;               /* 0x134 */
    void *model;            /* 0x138 */
    void *anim;             /* 0x13C */
    void *act;              /* 0x140 */
} Spell;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

typedef struct Mat34 { f32 m[12]; } Mat34;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00143180(Mat34 *, V3 *, V3 *, f32);
extern void FUN_0017e9c8(s32);
extern void FUN_0017ea50(void);
extern void gs_send_registers(void *, void *, s32, V3 *, Mat34 *, void *, s32, s32, s32);

static inline void m_68(void *o, u32 c)
{
    VE *e = VENT(o, 0x68);

    ((void (*)(void *, u32))e->f)((char *)o + e->d, c);
}

static inline void m_zero(Mat34 *m) { lib_memset(m, 0, sizeof(*m)); }

static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }

void SpellMirrorImage_v5(Spell *self)
{
    V3 d;
    Mat34 m;
    V3 t;
    V3 back;
    s32 i;

    m_68(o_138(self->obj), 0x7808080);
    if (self->state == 1 || self->state == 2) {
        V3 *dp;
        f32 s = FUN_00142c98(o_yaw(self->obj));
        f32 c = FUN_00142d50(o_yaw(self->obj));

        v3_set(&d, s, c, 0.0f);
        dp = &d;
        m_zero(&m);
        for (i = 0; i < self->n; i++) {
            Mat34 *mp = &m;

            t = self->pos[i];
            v3_neg(&back, &d);
            FUN_00143180(mp, &t, &back, 1.0f);
            FUN_0017e9c8(100);
            t = self->pos[i];
            /* nao gera instrucao: prende a copia antes dos argumentos constantes (idioma C23) */
            __asm__("" : "+m"(t));
            gs_send_registers(self->model, self->anim, 0, &t, mp, self->obj->pool, -1, 0, 0);
        }
        FUN_0017ea50();
    }
}
