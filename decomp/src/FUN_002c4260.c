/* Construtor derivado: chama a base com o dono, grava a vtable e guarda em +0x2DC o dono
 * convertido por dynamic_cast (NULL se o dono for nulo ou de outro tipo). */
#include "../include/function_names.h"
struct VT0 {
    short off;
    short pad;
    void *ti;
};

typedef struct Obj002c4260 {
    const void *vtable;
    char pad4[0x2DC - 4];
    void *target;
} Obj002c4260;

extern void StandardBehavior_construct(Obj002c4260 *self, char *owner);
extern void *lib_dynamic_cast(void *, void *, int, void *, void *, void *);
extern void boss_BigBrainiac_type(void);
extern void GameObject_type(void);
extern char D_003C3DA0[];

static inline void *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return lib_dynamic_cast(vt->ti, (void *)boss_BigBrainiac_type, 1, p + vt->off, (void *)GameObject_type, p);
}

Obj002c4260 *boss_BigBrainiacBehavior_construct(Obj002c4260 *self, char *owner)
{
    StandardBehavior_construct(self, owner);
    self->vtable = D_003C3DA0;
    self->target = dcast(owner);
    return self;
}
