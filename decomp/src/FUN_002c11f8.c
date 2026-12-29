#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VEnt { s16 delta; s16 index; void *(*fn)(void *); };
struct VArg { s16 delta; s16 index; void (*fn)(void *, void *); };
struct Obj__FUN_002c11f8 { struct VEnt *vt; };
typedef struct { s32 w[12]; } Info__FUN_002c11f8;

void *lib_memset(void *, s32, u32);
void FUN_00259510(void *, void *);
void FUN_00256c10(void *, void *, s32, s32);

static inline void info_clear(Info__FUN_002c11f8 *m) { lib_memset(m, 0, sizeof(*m)); }

void Swingable_v24(struct Obj__FUN_002c11f8 *self)
{
    s32 pad[4];
    Info__FUN_002c11f8 info;
    Info__FUN_002c11f8 *p;
    /* asm vazio (0 instruções): reserva os 16 bytes do quadro que o original tem a mais (CODEGEN_MAP C216) */
    __asm__("" : "=m"(pad));
    {
        void *s = self->vt[40].fn((char *)self + self->vt[40].delta);
        struct VArg *a = (struct VArg *)*(void **)s + 4;
        a->fn((char *)s + a->delta, self);
    }
    {
        void *s = self->vt[42].fn((char *)self + self->vt[42].delta);
        struct VEnt *e = (struct VEnt *)*(void **)s + 7;
        e->fn((char *)s + e->delta);
    }
    info_clear(&info);
    p = &info;
    FUN_00259510(self, p);
    FUN_00256c10(self, p, 1, 1);
}
