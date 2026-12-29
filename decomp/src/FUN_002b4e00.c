/* FUN_002b4e00: diz se a redoma colide com o objeto dado (1) ou o deixa passar (0). Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Obj {
    VE *vt;
} Obj;

typedef struct Handle {
    void *p;
} Handle;

asm(".extern D_003F9A8C, 4");
extern Obj *D_003F9A8C;
extern s64 actor_get_flags(void *);
extern void *handle_target(Handle *);

#define VC(T, o, n) ({ Obj *o_ = (Obj *)(o); ((T (*)(void *))o_->vt[n].f)((char *)o_ + o_->vt[n].d); })

s32 GLDome_v25(void *self, Obj *o)
{
    if (actor_get_flags(o) & ((s64)0x8000 << 21)) {
        if (actor_get_flags(o) & ((s64)0x8000 << 23)) {
            if (!D_003F9A8C)
                return 0;
            if (o == D_003F9A8C)
                return 1;
        }
        return 0;
    }
    if (actor_get_flags(o) & ((s64)0x8000 << 18)) {
        if (VC(s32, VC(Obj *, o, 38), 9)) {
            if (VC(Handle *, VC(Obj *, o, 38), 6)->p) {
                if (actor_get_flags(handle_target(VC(Handle *, VC(Obj *, o, 38), 6))) & ((s64)0x8000 << 21))
                    return 0;
            }
        }
    }
    return 1;
}
