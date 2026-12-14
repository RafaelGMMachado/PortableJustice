/* FUN_00131ec0: construtor: base FUN_0011b358, liga o bit 0 de +0xC e resolve 2 handles do ator. */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

typedef struct {
    s16 off;
    s16 pad;
    void *ti;
} VT0;

typedef struct {
    u8 pad0[0x260];
    void **unk260;
} Actor131EC0;

typedef struct {
    u8 pad0[8];
    void *vtbl;    /* 0x08 */
    u8 flags;      /* 0x0C */
    u8 padD[3];
    void *unk10;   /* 0x10 */
    void *unk14;   /* 0x14 */
} Obj131EC0;

extern void FUN_0011b358(Obj131EC0 *self, void *actor);
extern void *FUN_00346850(void *, void *, s32, void *, void *, void *);
extern void *FUN_00176f38(void *mgr, const char *name, s32 arg2);
extern void FUN_00386e40(void);
extern void FUN_003887f0(void);
extern char D_003B3980[];
extern char D_003CAFC0[];
extern char D_003CAFD0[];

static inline void *dcast(char *p)
{
    VT0 *vt;

    if (!p)
        return 0;
    vt = *(VT0 **)p;
    return FUN_00346850(vt->ti, (void *)FUN_00386e40, 1, p + vt->off, (void *)FUN_003887f0, p);
}

Obj131EC0 *FUN_00131ec0(Obj131EC0 *self, char *actor)
{
    void *mgr;

    FUN_0011b358(self, actor);
    self->vtbl = D_003B3980;
    self->unk10 = 0;
    self->flags |= 1;
    self->unk14 = 0;
    mgr = *((Actor131EC0 *)dcast(actor))->unk260;
    self->unk10 = FUN_00176f38(mgr, D_003CAFC0, 1);
    self->unk14 = FUN_00176f38(mgr, D_003CAFD0, 1);
    return self;
}
