#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

struct VEnt { short delta; short index; void *fn; };
typedef void *(*GetFn)(void *);
typedef f32 (*FloatFn)(void *);

typedef struct Ent {
    struct VEnt *vt;
} Ent;

typedef struct Handle {
    void *p;
} Handle;

typedef struct Obj {
    u8 pad0[0x4FC];
    Handle h[6];       /* 0x4FC */
    void *item[6];     /* 0x514 */
} Obj;

extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern s32 FUN_002a4970(void *);

static inline Ent *ent_get(Ent *o)
{
    struct VEnt *e = &o->vt[41];
    return (Ent *)((GetFn)e->fn)((char *)o + e->delta);
}

static inline f32 ent_value(Ent *o)
{
    struct VEnt *e = &o->vt[11];
    return ((FloatFn)e->fn)((char *)o + e->delta);
}

static inline s32 handle_ok(Handle *h)
{
    return h->p != 0;
}

/* soma o indice em bytes antes do campo, como o original (h[i] direto sofre reducao de forca) */
#define HANDLE(self, i) (((Obj *)((char *)(self) + (i) * (s32)sizeof(Handle)))->h)

s32 FUN_002c5390(Obj *self)
{
    s32 i;
    s32 total = 0;

    for (i = 0; i < 6; i++) {
        if (handle_ok(HANDLE(self, i))) {
            if (!(actor_get_flags(handle_target(HANDLE(self, i))) & 0x800000)) {
                if (ent_value(ent_get(handle_target(HANDLE(self, i)))) > 0.0f)
                    total += FUN_002a4970(self->item[i]);
            }
        }
    }
    return total;
}
