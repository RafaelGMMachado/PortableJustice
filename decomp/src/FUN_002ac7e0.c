#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef struct { s16 d; s16 i; f32 (*f)(void *); } VFlt;
typedef void (*PFS)(void *, void *, f32);
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Msg {
    void *from;
    f32 scale;
    V3 v;
    u16 id;
    s32 extra;
} Msg;

typedef struct Self {
    char *vt;
    char pad4[0x114];
    s32 voice;              /* 0x118 */
    char pad11C[0x1BC];
    void *sound;            /* 0x2D8 */
} Self;

extern void *lump_get_entry(char *a, char *b, s32 c);
extern s32 FUN_001a4640(void *snd, V3 *pos, f32 vol);
extern void FUN_001a36b8(s32 v);
extern void Breakable_v23(Self *self);
extern void FUN_00258758(Self *self, Msg *m);
extern char D_003E58D8[];
extern char D_003E58F8[];

static inline void *vcall(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return e->f((char *)o + e->d);
}

static inline f32 vflt(void *o, s32 off)
{
    VFlt *e = (VFlt *)(*(char **)o + off);
    return e->f((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void msg_init(Msg *m, void *from, f32 scale)
{
    m->from = from;
    m->scale = scale;
    v3_set(&m->v, 0.0f, 0.0f, 0.0f);
    m->id = 0;
    m->extra = 0;
}

void HydrogenGenerator_v23(Self *self)
{
    V3 pos;
    Msg msg;

    if (!self->sound) {
        self->sound = lump_get_entry(D_003E58D8, D_003E58F8, 1);
        if (self->sound) {
            pos = *(V3 *)vcall(self, 0x8);
            self->voice = FUN_001a4640(self->sound, &pos, 1.0f);
            FUN_001a36b8(self->voice);
        }
    }
    Breakable_v23(self);
    msg_init(&msg, self, 1.0f);
    {
        void *o = vcall(vcall(self, 0x120), 0x40);
        VE *e = VENT(o, 0x10);
        char *obj = (char *)o + e->d;

        ((PFS)e->f)(obj, &msg, vflt(vcall(self, 0x150), 0x68));
    }
    FUN_00258758(self, &msg);
}
