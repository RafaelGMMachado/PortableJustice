/* FUN_002a3b68 (PositionActor): cria um objeto 25 unidades acima do ator e toca o efeito dele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; V3 *(*fn)(void *); } VE;
typedef struct Actor { VE *vt; } Actor;

extern void *FUN_0017b380(s32 size);
extern void *JLH_Collectible_construct(void *mem, char *name, V3 *pos, s32 a3);
extern void *lump_get_entry(char *group, char *name, s32 a2);
extern void FUN_001a43f8(void *snd, void *obj, f32 vol);
extern char D_003E5630[];
extern char D_003E5668[];
extern char D_003F9908[];
extern s32 D_003F736C;

static inline V3 *pos_of(Actor *a) { VE *e = &a->vt[1]; return e->fn((char *)a + e->d); }

void *FUN_002a3b68(Actor *a)
{
    void *o;
    V3 pos;

    if (a) {
        pos = *pos_of(a);
        pos.z += 25.0f;
        o = JLH_Collectible_construct(FUN_0017b380(0xA0), D_003E5630, &pos, 0);
        if (D_003F736C)
            FUN_001a43f8(lump_get_entry(D_003F9908, D_003E5668, 1), o, 1.0f);
        return o;
    }
    return 0;
}
