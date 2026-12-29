/* FUN_0029db60: carrega o objeto de um fluxo de bytes e devolve quantos bytes consumiu.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Quat { f32 x, y, z, w; } Quat;

typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; void (*fn)(void *, u64); } VMask;
typedef struct { s16 delta; s16 index; void (*fn)(void *, void *); } VPtr;

extern char *FUN_00184ba8(s32 id);
extern void lib_strcpy(char *dst, char *src);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00143d68(void *, Quat *);
extern void *lump_get_entry(char *, char *, s32);

/* leitura de um campo do fluxo, avancando o ponteiro */
#define RD(T) (*(T *)((p += sizeof(T)) - sizeof(T)))

static inline Obj *vobj(Obj *o, s32 off)
{
    VObj *e = (VObj *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline void vmask(Obj *o, s32 off, u64 m)
{
    VMask *e = (VMask *)(o->vt + off);

    e->fn((char *)o + e->delta, m);
}

static inline void vptr(Obj *o, s32 off, void *a)
{
    VPtr *e = (VPtr *)(o->vt + off);

    e->fn((char *)o + e->delta, a);
}

s32 Prop_v27(Obj *self, char *p)
{
    char *start = p;
    char *a;
    char *b;
    char *c;
    Quat q;
    s32 group;
    void *anim0;
    void *anim1;

    a = FUN_00184ba8(RD(s32));
    b = FUN_00184ba8(RD(s32));
    c = FUN_00184ba8(RD(s32));
    lib_strcpy((char *)self + 0x58, a);
    lib_strcpy((char *)self + 0x68, b);
    lib_strcpy((char *)self + 0xA8, c);
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000000);
    group = RD(s8);
    if (group == -1) {
        /* bytes de alinhamento em volta da mascara de 64 bits */
        u64 m = *(u64 *)((p += 3 + sizeof(u64)) - sizeof(u64));


        p += 1;
        vmask(vobj(self, 0x138), 0x38, m);
    } else {
        vmask(vobj(self, 0x138), 0x38, (s64)1 << group);
    }
    q.x = RD(s8) * (1.0f / 127.0f);
    q.y = RD(s8) * (1.0f / 127.0f);
    q.z = RD(s8) * (1.0f / 127.0f);
    q.w = RD(s16) * 0.0001f;
    FUN_00143d68((char *)self + 0x104, &q);
    *(f32 *)((char *)self + 0x128) = RD(s16);
    *(f32 *)((char *)self + 0x12C) = RD(s16);
    *(f32 *)((char *)self + 0x130) = RD(s16);
    anim0 = lump_get_entry((char *)self + 0x58, (char *)self + 0x68, 1);
    anim1 = lump_get_entry((char *)self + 0x58, (char *)self + 0xA8, 1);
    vptr(vobj(self, 0x138), 0x18, anim0);
    vptr(vobj(self, 0x138), 0x28, anim1);
    return p - start;
}
