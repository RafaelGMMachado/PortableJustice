/* Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mat34;
typedef struct { f32 m[9]; } Mat33;
typedef struct { u16 a; u16 start; } Key;
typedef struct { s16 x, y, z, w; } Entry;
typedef struct { u8 pad0[0x30]; u16 keys; u8 pad32[0x2E]; u16 n; } Anim;

extern Key D_003FAF10;

s32 FUN_00180d48(Anim *);
void *lib_memset(void *, s32, s32); /* memset */
void FUN_00107ef8(void *, s32, Mat34 *);
void FUN_00140fb0(Mat34 *);
void FUN_00140f80(Mat33 *);
V3 *FUN_00142640(V3 *, Mat34 *, V3 *);
void FUN_001419e8(Mat33 *, s32, s16);
f32 FUN_00142c98(s32);
f32 FUN_00142d50(s32);

static inline void v3_clear(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void m34_zero(Mat34 *m) {
    lib_memset(m, 0, sizeof(*m));
}

/* Posicao (sem rotacao) e altura do quadro 'frame' da animacao: irma da FUN_00180f88. */
void FUN_00181338(Anim *o, Mat34 *m, s32 frame, V3 *out, f32 scale, f32 *outY) {
    union { V3 tmp; Key key; } u;
    char *p;
    s8 *hdr;
    Key *keys;
    s32 cnt;
    s32 i;
    s32 done;
    s32 rem;
    char *base;
    u32 c;

    p = (char *)o + o->n * 16;
    p += 16;
    if (frame >= FUN_00180d48(o)) {
        u.tmp.x = 0.0f;
        u.tmp.y = 0.0f;
        u.tmp.z = 0.0f;
        FUN_00142640(out, m, &u.tmp);
        *outY = 0.0f;
        return;
    }
    hdr = o->keys ? (s8 *)o + o->keys * 16 : 0;
    cnt = 1;
    if (hdr) cnt = *hdr;
    keys = hdr ? (Key *)(hdr + 1) : &D_003FAF10;
    rem = frame;
    base = p;
    done = 0;
    for (i = 0; i < cnt; i++) {
        u.key = keys[i];
        p += 4;
        for (;;) {
            p += 4;
            c = *(u16 *)p;
            p += 8;
            if (rem - (s32)c < 0) {
                p += rem * 8;
                done = 1;
                break;
            }
            rem -= c;
            p += c * 8;
            p += 4;
            if (c != 45 || *(s32 *)p == 0) break;
        }
        if (done) break;
        p = base + u.key.start * 8;
    }
    v3_set(&u.tmp, (f32)((Entry *)p)->x * 0.0625f * scale, (f32)((Entry *)p)->y * 0.0625f * scale, (f32)((Entry *)p)->z * 0.0625f * scale);
    FUN_00142640(out, m, &u.tmp);
    *outY = (f32)((Entry *)p)->w * scale;
}
