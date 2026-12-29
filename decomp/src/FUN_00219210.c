/* FUN_00219210 (TiaraProjectile): desenha o modelo da tiara, ou um brilho quando o modelo nao carregou.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x25C];
    void **names;           /* 0x260 */
} Actor;

typedef struct Node { char p00[0xC]; Actor *obj; } Node;
typedef struct Handle { Node *p; } Handle;

typedef struct Tiara {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[0x68];
    s32 maxLocks;           /* 0x78 */
    Handle hero;            /* 0x7C */
    V3 vel;                 /* 0x80 */
    f32 damage;             /* 0x8C */
    void *model;            /* 0x90 */
    void *tex;              /* 0x94 */
    Handle lock;            /* 0x98 */
    s32 trail;              /* 0x9C */
    s32 locks;              /* 0xA0 */
    s32 homing;             /* 0xA4 */
    s32 hit;                /* 0xA8 */
    s32 age;                /* 0xAC */
    s32 lostAt;             /* 0xB0 */
    s32 fB4;                /* 0xB4 */
    s32 sound;              /* 0xB8 */
    s16 angle;              /* 0xBC */
    s32 explodeAt;          /* 0xC0 */
    V3 fC4;                 /* 0xC4 */
    Handle last;            /* 0xD0 */
    s32 stuck;              /* 0xD4 */
} Tiara;

typedef struct Mat34 { f32 m[12]; } Mat34;

extern char D_003DC9F0[];
extern s32 D_003FAC0C;
extern void *lib_memset(void *, s32, u32);
extern void FUN_00259510(void *, Mat34 *);
extern s32 FUN_00167d10(void);
extern void FUN_00142318(Mat34 *, f32);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, s32, s32, s32, s32);
extern void debug_print(s32, char *, ...);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s32, s32);

static inline V3 *o_pos(void *p) { VE *e = &((Actor *)p)->vt[1]; return ((V3 *(*)(void *))e->f)((char *)p + e->d); }

void TiaraProjectile_v24(Tiara *self)
{
    Mat34 m;
    Mat34 *pm = &m;
    V3 p;

    lib_memset(pm, 0, sizeof(m));
    FUN_00259510(self, pm);
    FUN_00142318(pm, FUN_00167d10() != 11 ? 1.75f : 1.0f);
    if (self->model) {
        p = *o_pos(self);
        gs_send_registers(self->model, self->tex, 1, BYREF_ARG(p), pm, 0, -1, 0, 0);
    } else {
        debug_print(0x1000, D_003DC9F0);
        p = *o_pos(self);
        face_sprite_add(BYREF_ARG(p), -10.0f, 6000.0f, 160, 170, 200, 32, D_003FAC0C, 0, 0);
    }
}
