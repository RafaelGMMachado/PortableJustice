typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { s16 off; s16 pad; void *fn; } VEntry;
typedef struct { s16 off; s16 pad; void *ti; } VHead;
typedef struct { VHead *vt; } Poly;
typedef struct { VEntry *vt; } Obj;
typedef struct { void *p; void *a; void *b; } Handle;
typedef struct { void *tgt; } Text;
typedef struct Widget {
    Obj *mgr;
    char pad4[0xC];
    char *vt;
    s32 f14;
    Handle h18;
    Handle h24;
} Widget;
typedef struct { char pad0[0xC8]; s32 fC8; } Panel;

typedef struct { u32 s; } Seed;
extern Seed D_003F7278;
extern char D_003BEFE8[];
extern char D_003E4628[];
extern char D_003E4638[];
extern char D_003E4648[];
extern char D_003E4658[];
extern char D_003E4668[];
extern char D_003E4678[];
extern char D_003E4688[];
extern void FUN_00395ac0(void);
extern void FUN_003887f0(void);
void *FUN_00176f38(char *name, char *sub, s32 warn);
void FUN_0027e0d8(Widget *self, Poly *owner, s32 baseArg);
extern void *FUN_00346850(void *, void *, s32, void *, void *, void *);

static inline void HandleInit(Handle *h)
{
    h->p = 0;
    h->a = 0;
    h->b = 0;
}

static inline s32 Rand(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline u32 RandN(u32 n)
{
    return (u32)Rand() % n;
}

static inline Obj *GetObj(Obj *m)
{
    VEntry *e = &m->vt[39];
    return ((Obj *(*)(void *))e->fn)((char *)m + e->off);
}

static inline void SetTitle(Obj *o, void *s)
{
    VEntry *e = &o->vt[3];
    ((void (*)(void *, void *))e->fn)((char *)o + e->off, s);
}

static inline void SetBody(Obj *o, void *s)
{
    VEntry *e = &o->vt[5];
    ((void (*)(void *, void *))e->fn)((char *)o + e->off, s);
}

static inline Panel *ToPanel(Poly *p)
{
    return p ? (Panel *)FUN_00346850(p->vt->ti, (void *)FUN_00395ac0, 1, (char *)p + p->vt->off, (void *)FUN_003887f0, p) : 0;
}

Widget *FUN_0028c690(Widget *self, Poly *owner, s32 baseArg)
{
    char *title;
    char *body;
    u16 k;

    FUN_0027e0d8(self, owner, baseArg);
    self->vt = D_003BEFE8;
    self->f14 = 0;
    HandleInit(&self->h18);
    HandleInit(&self->h24);
    k = RandN(3);
    if (k == 0) {
        title = FUN_00176f38(D_003E4628, D_003E4638, 1);
        body = FUN_00176f38(D_003E4628, D_003E4648, 1);
    } else if (k == 1) {
        title = FUN_00176f38(D_003E4628, D_003E4658, 1);
        body = FUN_00176f38(D_003E4628, D_003E4668, 1);
    } else {
        title = FUN_00176f38(D_003E4628, D_003E4678, 1);
        body = FUN_00176f38(D_003E4628, D_003E4688, 1);
    }
    SetTitle(GetObj(self->mgr), title);
    SetBody(GetObj(self->mgr), body);
    ToPanel(owner)->fC8 = 1;
    return self;
}
