#include "../include/function_names.h"
#include "../include/ee_abi.h"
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

void FUN_00180f88(Anim *o, void *model, BYREF_PARAM(V3, pos), s16 angle, s32 frame, V3 *out, f32 *outY, Mat33 *mat, f32 scale) { BYREF_LOCAL(V3, pos)
    V3 res;
    union { V3 tmp; Key key; } u;
    char *p;
    s32 n;
    s32 a;
    f32 s;
    f32 co;
    f32 x;
    f32 y;

    p = (char *)o + o->n * 16;
    p += 16;
    n = FUN_00180d48(o);
    v3_clear(&res);
    if (frame >= n) {
        v3_set(&u.tmp, 0.0f, 0.0f, 0.0f);
        res = u.tmp;
        if (outY) *outY = 0.0f;
        if (mat) FUN_00140f80(mat);
    } else {
        s8 *hdr;
        Key *keys;
        s32 cnt;
        s32 i;
        s32 done;
        s32 rem;
        char *base;
        u32 c;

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
        {
            Mat34 m;
            m34_zero(&m);
            if (model) {
                FUN_00107ef8(model, (u8)((Entry *)p)->w >> 2, &m);
            } else {
                FUN_00140fb0(&m);
            }
            v3_set(&u.tmp, (f32)((Entry *)p)->x * 0.0625f, (f32)((Entry *)p)->y * 0.0625f, (f32)((Entry *)p)->z * 0.0625f);
            res = u.tmp;
            FUN_00142640(&res, &m, &res);
            if (outY) *outY = (f32)((Entry *)p)->w * scale;
            if (mat) {
                mat->m[0] = m.m[0];
                mat->m[1] = m.m[1];
                mat->m[2] = m.m[2];
                mat->m[3] = m.m[3];
                mat->m[4] = m.m[4];
                mat->m[5] = m.m[5];
                mat->m[6] = m.m[6];
                mat->m[7] = m.m[7];
                mat->m[8] = m.m[8];
                FUN_001419e8(mat, 2, angle - 0x4000);
            }
        }
    }
    a = angle - 0x4000;
    s = FUN_00142c98(a);
    co = FUN_00142d50(a);
    x = -res.x;
    y = res.y;
    res.z = res.z * scale;
    res.x = (x * s + y * co) * scale;
    res.y = (x * co - y * s) * scale;
    res.x += pos.x;
    res.y += pos.y;
    res.z += pos.z;
    *out = res;
}
