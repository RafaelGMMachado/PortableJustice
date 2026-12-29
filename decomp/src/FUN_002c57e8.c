#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Obj__FUN_002c57e8 {
    char pad0[0x4B0];
    s32 state;
};
void ScriptActor_v26(void *, s32, void *);
/* A ordem deste protótipo é só para o casamento (os registradores EABI são os mesmos). A definição
   é (lo, hi, a, b, flags, ...): no port as duas declarações precisam ser unificadas. */
#ifdef __mips__
void FUN_00163408(f32, void *, void *, u32, f32, s32, f32 *, s32 *, void *);
#else
void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, void *);
#endif

#ifdef __mips__
static inline void hit(void *src, void *self) { FUN_00163408(10.0f, src, self, 0x40000020, 10.0f, 0, 0, 0, 0); }
#else
static inline void hit(void *src, void *self) { FUN_00163408(10.0f, 10.0f, src, self, 0x40000020, 0, 0, 0, 0); }
#endif

void boss_BigBrainiac_v26(struct Obj__FUN_002c57e8 *self, s32 kind, void *src)
{
    if (self->state == 7) {
        if (kind & 2)
            hit(src, self);
        else
            ScriptActor_v26(self, 4, 0);
    } else if (self->state == 8) {
        if (kind & 2)
            hit(src, self);
        else
            ScriptActor_v26(self, kind, src);
    } else {
        ScriptActor_v26(self, kind, src);
    }
}
