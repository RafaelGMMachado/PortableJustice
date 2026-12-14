/* Construtor derivado: base FUN_0026bb60 (posição por valor), texto em +0x120 com duas fontes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    f32 x, y, z;
} Vec2AC188;

typedef struct {
    u8 pad0[0x10];
} Member2AC188;

typedef struct {
    /* 0x000 */ void *vtbl;
    /* 0x004 */ u8 pad4[0x114];
    /* 0x118 */ s32 unk118;
    /* 0x11C */ u8 pad11C[4];
    /* 0x120 */ Member2AC188 m;
} Obj2AC188;

void FUN_0026bb60(Obj2AC188 *self, void *arg1, const Vec2AC188 *pos);  /* extern */
void FUN_002bf378(Member2AC188 *m);                                    /* extern */
void FUN_002bf440(Member2AC188 *m, void *res);                         /* extern */
void FUN_002bf488(Member2AC188 *m, void *res);                         /* extern */
void *FUN_00176f38(const char *group, const char *name, s32 arg2);     /* extern */
void FUN_00181d58(Obj2AC188 *self);                                    /* extern */
extern s32 D_003C1D80[];
extern char D_003E58A8[];
extern char D_003E58B8[];
extern char D_003E58C8[];

Obj2AC188 *FUN_002ac188(Obj2AC188 *self, void *arg1, Vec2AC188 pos) {
    FUN_0026bb60(self, arg1, &pos);
    self->unk118 = 0;
    self->vtbl = D_003C1D80;
    FUN_002bf378(&self->m);
    FUN_002bf440(&self->m, FUN_00176f38(D_003E58A8, D_003E58B8, 1));
    FUN_002bf488(&self->m, FUN_00176f38(D_003E58A8, D_003E58C8, 1));
    FUN_00181d58(self);
    return self;
}
