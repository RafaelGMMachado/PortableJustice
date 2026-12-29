#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Vec3 { f32 x, y, z; };
struct Quat { f32 x, y, z, w; };
struct Track { s16 tpos; s16 trot; struct Vec3 pos; struct Vec3 dpos; struct Quat rot; struct Quat drot; };
struct Anim { s32 count; s32 x4; u16 *data; };
struct State;
struct Owner { struct Anim *anim; struct State *state; char p8[0x10]; f32 time; u16 flags; };
struct State {
    u16 *data;
    s32 bit;
    s32 time;
    struct State *prev;
    struct State *next;
    struct Owner *owner;
    s16 x18;
    s16 x1a;
    struct Track track[1];
};
struct Ref { struct State *p; };
extern struct Ref D_003FA904;
extern struct Ref D_003FA908;
extern struct State *FUN_00105050(void);
extern s32 FUN_00104db8(struct Quat *q);

static inline void append(struct State *n)
{
    n->prev = D_003FA904.p;
    D_003FA904.p->next = n;
    D_003FA904.p = n;
    n->next = 0;
}

#define READ(dst, T, data, bit, n) { \
    u16 *p_ = (u16 *)((((bit) >> 4) * 2) + (__PTRDIFF_TYPE__)(data)); \
    s32 sh_ = (bit) & 15; \
    (bit) += (n); \
    dst = (T)(((p_[0] << 16) | p_[1]) << sh_) >> (32 - (n)); }

static inline void VSet(struct Vec3 *v, f32 x, f32 y, f32 z)
{
    v->x = x; v->y = y; v->z = z;
}

static inline void VScale(struct Vec3 *r, struct Vec3 *v, f32 s)
{
    VSet(r, v->x * s, v->y * s, v->z * s);
}

static inline void VAdd(struct Vec3 *a, struct Vec3 *b)
{
    a->x += b->x; a->y += b->y; a->z += b->z;
}

static inline void QSet(struct Quat *q, f32 w, f32 x, f32 y, f32 z)
{
    q->w = w; q->x = x; q->y = y; q->z = z;
}

static inline void QScale(struct Quat *r, struct Quat *q, f32 s)
{
    QSet(r, q->w * s, q->x * s, q->y * s, q->z * s);
}

static inline void QAdd(struct Quat *a, struct Quat *b)
{
    a->w += b->w; a->x += b->x; a->y += b->y; a->z += b->z;
}

static inline void SetT(s16 *d, s32 v)
{
    *d = v;
}

void anim_update_pose(struct Owner *self)
{
    struct Quat unused;
    struct State *st;
    s32 frame;
    s32 count;
    s32 pos;
    u16 *src;

    if (self->state == 0) {
        struct State *n = FUN_00105050();
        n->owner = self;
        self->state = n;
    }
    {
        struct State *n = self->state;
        if (n->next) {
            if (n->prev)
                n->prev->next = n->next;
            else
                D_003FA908.p = n->next;
            n->next->prev = n->prev;
            append(n);
        }
    }
    st = self->state;
    frame = (s32)self->time;
    count = self->anim->count;
    if (frame < st->time) {
        u16 *data;
        s32 bit;
        s32 i;

        st->time = 0;
        bit = 0;
        data = self->anim->data;
        for (i = 0; i < count; i++) {
            s32 type;

            st->track[i].tpos = 0;
            st->track[i].trot = 0;
            { u16 *p = (u16 *)(((bit >> 4) * 2) + (__PTRDIFF_TYPE__)data);
              s32 sh = bit & 15;
              bit += 4;
              type = (p[0] << 16) | p[1];
              type <<= sh;
              type = (u32)type >> 28; }
            if (!(self->flags & 0x800) || i != 0) {
                s32 n = type + 1;
                { s32 v_; READ(v_, s32, data, bit, n); st->track[i].pos.x = v_ * (1.0f / 64.0f); }
                { s32 v_; READ(v_, s32, data, bit, n); st->track[i].pos.y = v_ * (1.0f / 64.0f); }
            } else {
                s32 n = type + 1;
                bit += n;
                bit += n;
            }
            {
                s32 n = type + 1;
                { s32 v_; READ(v_, s32, data, bit, n); st->track[i].pos.z = v_ * (1.0f / 64.0f); }
            }
            st->track[i].dpos.x = st->track[i].dpos.y = st->track[i].dpos.z = 0.0f;
            {
            s32 n; { u32 v_; READ(v_, u32, data, bit, 4); n = v_ + 1; }
            { s32 v_; READ(v_, s32, data, bit, n); st->track[i].rot.w = v_ * (1.0f / 4096.0f); }
            { s32 v_; READ(v_, s32, data, bit, n); st->track[i].rot.x = v_ * (1.0f / 4096.0f); }
            { s32 v_; READ(v_, s32, data, bit, n); st->track[i].rot.y = v_ * (1.0f / 4096.0f); }
            { s32 v_; READ(v_, s32, data, bit, n); st->track[i].rot.z = v_ * (1.0f / 4096.0f); }
            }
            st->track[i].drot.w = st->track[i].drot.x = st->track[i].drot.y = st->track[i].drot.z = 0.0f;
        }
        st->bit = bit;
        st->data = data;
        st->x18 = FUN_00104db8(&st->track[0].rot);
    }
    while (1) {
        s32 time;
        s32 type;
        s32 bone;
        s32 now;

        pos = st->bit;
        src = st->data;
        { u32 v_; READ(v_, u32, src, pos, 8); time = st->time + v_; }
        if (frame >= time) {
        st->time = time;
#ifdef __mips__
        asm("" : "=r"(now) : "0"(time));
#else
        now = time;
#endif
        READ(type, s32, src, pos, 1);
        { u16 *p = (u16 *)(((pos >> 4) * 2) + (__PTRDIFF_TYPE__)src);
          s32 sh = pos & 15;
          bone = (p[0] << 16) | p[1];
          bone <<= sh;
          bone = (u32)bone >> 26;
          pos += 6;
        }
        if (type) {
            s32 n;
            f32 dt = now - st->track[bone].tpos;
            struct Vec3 d;

            VScale(&d, &st->track[bone].dpos, dt);

            VAdd(&st->track[bone].pos, &d);
            { u32 v_; READ(v_, u32, src, pos, 4); n = v_ + 1; }
            { s32 v_; READ(v_, s32, src, pos, n); st->track[bone].dpos.x = v_ * (1.0f / 256.0f); }
            { s32 v_; READ(v_, s32, src, pos, n); st->track[bone].dpos.y = v_ * (1.0f / 256.0f); }
            { s32 v_; READ(v_, s32, src, pos, n); st->track[bone].dpos.z = v_ * (1.0f / 256.0f); }
            SetT(&st->track[bone].tpos, now);
        } else {
            s32 n;
            f32 dt = time - st->track[bone].trot;
            struct Quat d;

            QScale(&d, &st->track[bone].drot, dt);

            QAdd(&st->track[bone].rot, &d);
            { u32 v_; READ(v_, u32, src, pos, 4); n = v_ + 1; }
            { s32 v_; READ(v_, s32, src, pos, n); st->track[bone].drot.w = v_ * (1.0f / 131072.0f); }
            { s32 v_; READ(v_, s32, src, pos, n); st->track[bone].drot.x = v_ * (1.0f / 131072.0f); }
            { s32 v_; READ(v_, s32, src, pos, n); st->track[bone].drot.y = v_ * (1.0f / 131072.0f); }
            { s32 v_; READ(v_, s32, src, pos, n); st->track[bone].drot.z = v_ * (1.0f / 131072.0f); }
            st->track[bone].trot = time;
        }
        st->bit = pos;
        } else break;
    }
}
