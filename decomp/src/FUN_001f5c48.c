/* Posicao de um osso do modelo do personagem: preenche a saida e devolve 1 se o indice existir.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef void *(*PFP)(void *);
typedef V3 *(*PFV)(void *);
typedef f32 (*PFF)(void *);

extern char D_003DA1F8[];
extern char D_003DA230[];
extern void debug_print(s32, char *, ...);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, void *, s32, V3 *, void *, s32, f32);

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline V3 *vpos(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFV)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }

s32 FUN_001f5c48(void *self, s32 bone, V3 *out, void *dir)
{
    s32 count;

    if (vget(vget(self, 0x138), 0x10) != 0) {
    count = FUN_00180d48(vget(vget(self, 0x138), 0x10));
    if (count == 0) {
        debug_print(0x800, D_003DA1F8);
        return 0;
    }
    if (bone < count) {
        void *model = vget(vget(self, 0x138), 0x10);
        void *pose = vget(vget(vget(self, 0x120), 0x40), 0x58);
        V3 at = *vpos(self, 8);
        void *rot = vget(self, 0x18);

        FUN_00180f88(model, pose, &at, rot, bone, out, dir, 0, vflt(self, 0x78));
        return 1;
    }
    debug_print(0x800, D_003DA230, bone, count);
    }
    return 0;
}
