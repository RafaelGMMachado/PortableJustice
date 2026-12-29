#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z, w; } Q;
typedef struct { f32 time; s16 event; u8 fired; u8 pad; } Ev;
typedef struct { s32 time; char pad[0x18]; } Key;
typedef struct Anim {
    s32 x0;
    s32 end;
    char p8[0xC];
    Ev ev[4];
    char p34[4];
    Key *keys;
    u8 group;
    char p3d[0xB];
    s64 kind;
} Anim;
struct Slot;
typedef struct Inst {
    char p0[0x14];
    struct Slot *owner;
    u16 angle;
    char p1a[2];
    s16 moveFrame;
    s16 rotFrame;
    V2 pos;
    char p28[4];
    V2 vel;
    char p34[4];
    Q rot;
    Q rotVel;
} Inst;
typedef struct Slot {
    Anim *anim;
    Inst *inst;
    f32 w0;
    f32 d0;
    f32 w1;
    f32 d1;
    f32 time;
    s16 flags;
    s16 key;
} Slot;
typedef struct { char p0[0x610]; s32 x610; } Link;
typedef struct {
    Link *link;
    s8 count;
    s8 pad5;
    u16 flags;
    Slot slot[1];
} Obj;

extern struct { u8 stamp; u8 count; } D_004BF920[];
extern s32 D_003F7370;
extern s8 D_006978A0[];

extern void FUN_00107290(Obj *self);
extern void anim_update_pose(Slot *s);
extern void anim_fire_sound_events(Anim *a, s32 from, s32 to, void *pos);
extern s32 FUN_00104db8(Q *q);

static inline f32 fmin(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline void v2_set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}

static inline void v2_zero(V2 *r)
{
    V2 z;
    v2_set(&z, 0.0f, 0.0f);
    *r = z;
}

static inline void q_set(Q *r, f32 w, f32 x, f32 y, f32 z)
{
    r->z = z;
    r->w = w;
    r->x = x;
    r->y = y;
}

static inline void q_scale(Q *r, Q *a, f32 s)
{
    q_set(r, a->w * s, a->x * s, a->y * s, a->z * s);
}

static inline void q_add(Q *r, Q *a, Q *b)
{
    q_set(r, a->w + b->w, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void turn_apply(Slot *s, u16 *turn)
{
    Inst *n = s->inst;
    Q q;
    Q d;
    s32 a;

    q_scale(&d, &n->rotVel, s->time - (f32)n->rotFrame);
    q_add(&q, &n->rot, &d);
    a = FUN_00104db8(&q);
    *turn += a - n->angle;
    n->angle = a;
}

#define KEYS_RUN(limit)                                              \
    while ((f32)a->keys[s->key].time < (limit)) {                    \
        s32 from = s->key;                                           \
        s32 to = from + 1;                                           \
        if (a->keys[to].time == a->keys[from].time)                  \
            do {                                                     \
                to++;                                                \
            } while (a->keys[to].time == a->keys[from].time);         \
        if (!mute)                                                   \
            FUN_00106398(a, from, to, pos);                          \
        s->key = to;                                                 \
    }

s16 anim_advance(Obj *self, f32 dt, void *pos, V2 *move, u16 *turn)
{
    s32 i;
    s32 flags = 0;
    s16 events = 0;
    f32 remain = 1.0f;

    if (self->link) {
        self->link->x610 = 0;
        self->link = 0;
    }
    if (move) {
        v2_zero(move);
    }
    if (turn)
        *turn = 0;
    FUN_00107290(self);

    for (i = self->count - 1; i >= 0; i--) {
        Slot *s = &self->slot[i];
        Anim *a;
        s32 j;
        f32 t;
        f32 m;
        f32 w;

        flags |= s->flags;
        for (j = 0; j < 4; j++) {
            f32 t = s->anim->ev[j].time * 60.0f;
            s->anim->ev[j].fired = 0;
            if (s->time <= t && t < s->time + dt && s->anim->ev[j].event) {
                events |= s->anim->ev[j].event;
                s->anim->ev[j].fired = 1;
            }
        }
        t = s->time;
        if (!(s->flags & 0x2000)) {
            s->time = (s->flags & 0x40) ? t + 1.0f : t + dt;
        }
        if (s->time < 0.0f)
            continue;
        a = s->anim;
        if (a->keys && pos && i == self->count - 1) {
            s32 mute;

            if (s->key > 0 && t <= (f32)a->keys[s->key - 1].time)
                s->key = 0;
            while ((f32)a->keys[s->key].time < t)
                s->key++;
            mute = 0;
            {
                s32 g = s->anim->group;
                if (g) {
                    if (D_004BF920[g].stamp != (D_003F7370 & 0xFF)) {
                        D_004BF920[g].stamp = D_003F7370;
                        D_004BF920[g].count = 1;
                    } else if (D_006978A0[g] - 2 < D_004BF920[g].count) {
                        mute = 1;
                    } else {
                        D_004BF920[g].count++;
                    }
                }
            }
            KEYS_RUN(s->time);
            if ((f32)s->anim->end <= s->time && (s->flags & 1)) {
                f32 rest;
                s->key = 0;
                rest = s->time - (f32)s->anim->end;
                KEYS_RUN(rest);
            }
        }
        w = fmin(s->w0, s->w1);
        m = w;
        w = fmin(w, remain);
        if (w > 1.0f)
            w = 1.0f;
        if (w < 0.0f)
            w = 0.0f;
        { f32 z = m; if (z < 0.0f) z = 0.0f; m = z; }
        if (!s->anim->kind) {
            remain -= m;
            if (remain < 0.0f)
                remain = 0.0f;
        }
        if ((f32)s->anim->end <= s->time) {
            if (s->flags & 1) {
                if (s->flags & 0x800) {
                    f32 old = s->time;
                    Inst *n;
                    f32 d;
                    f32 x;
                    f32 y;

                    s->time = (f32)s->anim->end;
                    anim_update_pose(s);
                    n = s->inst;
                    d = s->time - (f32)n->moveFrame;
                    x = n->pos.x + n->vel.x * d;
                    y = n->pos.y + n->vel.y * d;
                    n->pos.x = 0.0f;
                    n->pos.y = 0.0f;
                    v2_set(move, move->x + x * w, move->y + y * w);
                    s->time = old;
                }
                if (s->flags & 0x4000) {
                    f32 old = s->time;
                    s->time = (f32)s->anim->end;
                    anim_update_pose(s);
                    turn_apply(s, turn);
                    s->time = old;
                }
                do {
                    s->time -= (f32)s->anim->end;
                } while ((f32)s->anim->end <= s->time);
            } else if (s->flags & 4) {
                s->time = (f32)s->anim->end;
                flags |= 0x80;
                if (i == self->count - 1)
                    flags |= 0x400;
            } else {
                s->w1 = 0.0f;
                s->d1 = 0.0f;
            }
        }
        if (s->flags & 0x40) {
            s->w0 += s->d0;
            s->w1 += s->d1;
        } else {
            s->w0 += s->d0 * dt;
            s->w1 += s->d1 * dt;
        }
        if (s->w1 <= 0.0f && !(s->flags & 0x200)) {
            s32 k;

            if (self->slot[i].inst) {
                self->slot[i].inst->owner = 0;
                self->slot[i].inst = 0;
            }
            for (k = i; k < self->count - 1; k++) {
                self->slot[k] = *(&self->slot[k] + 1);
                if (self->slot[k].inst)
                    self->slot[k].inst->owner = &self->slot[k];
            }
            self->slot[self->count - 1].inst = 0;
            self->count--;
        } else if (s->flags & 2) {
            if (fmin(s->w0, s->w1) >= 1.0f && i > 0) {
                s32 k;
                s32 n = 0;

                for (k = 0; k < self->count; k++) {
                    if (k < i && !(self->slot[k].flags & 0x1000)) {
                        if (self->slot[k].inst) {
                            self->slot[k].inst->owner = 0;
                            self->slot[k].inst = 0;
                        }
                    } else {
                        self->slot[n] = self->slot[k];
                        if (self->slot[k].inst && n != k) {
                            self->slot[n].inst->owner = &self->slot[n];
                            self->slot[k].inst = 0;
                        }
                        n++;
                    }
                }
                self->count = n;
                break;
            }
        }
    }

    self->flags = flags;
    if (flags & 0x800) {
        s32 n;

        remain = 1.0f;
        for (n = self->count - 1; n >= 0; n--) {
            Slot *s = &self->slot[n];
            f32 m;
            f32 w;

            if (s->anim) {
                w = fmin(s->w0, s->w1);
                m = w;
                w = fmin(w, remain);
                if (w > 1.0f)
                    w = 1.0f;
                if (w < 0.0f)
                    w = 0.0f;
                { f32 z = m; if (z < 0.0f) z = 0.0f; m = z; }
                if (!s->anim->kind) {
                    remain -= m;
                    if (remain < 0.0f)
                        remain = 0.0f;
                }
                if (s->flags & 0x800) {
                    Inst *n;
                    f32 d;
                    f32 x;
                    f32 y;

                    anim_update_pose(s);
                    n = s->inst;
                    d = s->time - (f32)n->moveFrame;
                    x = n->pos.x + n->vel.x * d;
                    y = n->pos.y + n->vel.y * d;
                    v2_set(&n->pos, n->pos.x - x, n->pos.y - y);
                    v2_set(move, move->x + x * w, move->y + y * w);
                }
            }
        }
    }
    if (self->flags & 0x4000) {
        s32 k;

        for (k = 0; k < self->count; k++) {
            Slot *s = &self->slot[k];

            if (s->anim && (s->flags & 0x4000)) {
                anim_update_pose(s);
                turn_apply(s, turn);
            }
        }
    }
    return events;
}
