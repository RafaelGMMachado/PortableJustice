/* FUN_00391040 (SkillPolymorph): diz se a habilidade pode ser usada no alvo; sem alvo, basta a habilidade estar
 * liberada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct SkillPolymorph { char p000[0x370]; void *f370; } SkillPolymorph;
extern void *EffectNoBunny_type(void);

extern s64 actor_get_flags(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((void * (*)(void *))e->f)((char *)o + e->d); }

s32 SkillPolymorph_v8(SkillPolymorph *self, void *actor)
{
    if (actor) {
        void *p;

        if (actor_get_flags(actor) & ((s64)0x8000 << 23))
            return 0;
        {
            void *l = o_150(actor);
            VE *e = VENT(l, 0x20);
            char *o = (char *)l + e->d;

            p = ((void *(*)(void *, void *))e->f)(o, EffectNoBunny_type());
        }
        if (p)
            return 0;
    } else {
        return self->f370 != 0;
    }
    return 1;
}
