/* Construtor derivado: chama a base com o dono, grava a vtable e guarda em +0x2DC o dono
 * convertido por dynamic_cast (NULL se o dono for nulo ou de outro tipo). */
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

extern void FUN_002bd7b8(Obj002c4260 *self, char *owner);
extern void *FUN_00346850(void *, void *, int, void *, void *, void *);
extern void FUN_0039a990(void);
extern void FUN_003887f0(void);
extern char D_003C3DA0[];

static inline void *dcast(char *p)
{
    struct VT0 *vt;

    if (!p)
        return 0;
    vt = *(struct VT0 **)p;
    return FUN_00346850(vt->ti, (void *)FUN_0039a990, 1, p + vt->off, (void *)FUN_003887f0, p);
}

Obj002c4260 *FUN_002c4260(Obj002c4260 *self, char *owner)
{
    FUN_002bd7b8(self, owner);
    self->vtable = D_003C3DA0;
    self->target = dcast(owner);
    return self;
}
