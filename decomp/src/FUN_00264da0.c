/* FUN_00264da0: le os parametros de um personagem; o nome de cada chave e um
 * prefixo curto mais o id (hipotese: tabela de atributos). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Str16 { u64 w[2]; } Str16;
typedef struct Tag { s32 w; } Tag;

typedef struct Self {
    char p0[4];
    s32 handle;          /* 0x04 */
    char p8[4];
    s8 id;               /* 0x0C */
    char pD[3];
    s8 v10;
    s8 v11;
    s8 v12;
    s8 v13;
    s8 v14;
    s8 v15;
    s8 v16;
    s8 v17;
    s16 v18;
    s16 v1A;
    s16 v1C;
    s8 v1E;
    s8 v1F;
    s8 v20;
    s8 v21;
    s16 v22;
    s16 v24;
    s16 v26;
    s16 v28;
    s16 v2A;
    s16 v2C;
    s16 v2E;
    s16 v30;
    s16 v32;
    s16 v34;
    s16 v36;
    s16 v38;
    s16 v3A;
    s32 v3C;
    s32 v40;
    u8 flags;            /* 0x44 */
    char p45[0x6F];
    s8 vB4;              /* 0xB4 */
} Self;

extern Str16 D_003E2D60;
extern char D_003F9290[];
extern char D_003F9298[];
extern char D_003F92A0[];
extern char D_003F92A8[];
extern char D_003F92B0[];
extern char D_003F92B8[];
extern char D_003F92C0[];
extern char D_003F92C8[];
extern char D_003F92D0[];
extern char D_003F92D8[];
extern char D_003F92E0[];
extern char D_003F92E8[];
extern char D_003F92F0[];
extern char D_003F92F8[];
extern char D_003F9300[];
extern char D_003F9308[];
extern char D_003F9310[];
extern char D_003F9318[];
extern char D_003F9320[];
extern char D_003F9328[];
extern char D_003F9330[];
extern char D_003F9338[];
extern char D_003F9340[];
extern char D_003F9348[];
extern char D_003F9350[];
extern char D_003F9358[];
extern char D_003F9360[];
extern char D_003F9368[];
extern char D_003F9370[];
extern char D_003F9378[];
extern char D_003F9380[];
extern char D_003F9388[];
extern char D_003F9390[];
extern char D_003F9398[];

extern void *handle_target(s32 *);
extern void lib_sprintf(char *, char *, s32);
extern void lib_strcat(void *, char *);
extern s32 FUN_00188b10(void *, void *, s32);
extern void FUN_00265410(Self *);

static inline s32 read_key(void *obj, Str16 *key, char *tag, char *suffix)
{
    *(Tag *)key = *(Tag *)tag;
    lib_strcat(key, suffix);
    return FUN_00188b10(obj, key, 0);
}

#define READ(tag) read_key(obj, key, tag, num)

void FUN_00264da0(Self *self)
{
    void *obj = handle_target(&self->handle);
    char num[16];
    Str16 key[2];

    if (self->id == -1)
        num[0] = 0;
    else
        lib_sprintf(num, D_003F9290, self->id);
    key[0] = D_003E2D60;
    lib_strcat(key, num);
    if (!FUN_00188b10(obj, key, 0))
        return;
    self->v10 = READ(D_003F9298);
    self->v11 = READ(D_003F92A0);
    self->v12 = READ(D_003F92A8);
    self->v13 = READ(D_003F92B0);
    self->v14 = READ(D_003F92B8);
    self->v15 = READ(D_003F92C0);
    self->v16 = READ(D_003F92C8);
    self->v17 = READ(D_003F92D0);
    self->v18 = READ(D_003F92D8);
    self->v1A = READ(D_003F92E0);
    self->v1C = READ(D_003F92E8);
    self->v1E = READ(D_003F92F0);
    self->v1F = READ(D_003F92F8);
    self->v20 = READ(D_003F9300);
    self->v21 = READ(D_003F9308);
    self->v22 = READ(D_003F9310);
    self->v24 = READ(D_003F9318);
    self->v26 = READ(D_003F9320);
    self->v28 = READ(D_003F9328);
    self->v2A = READ(D_003F9330);
    self->v2C = READ(D_003F9338);
    self->v2E = READ(D_003F9340);
    self->v30 = READ(D_003F9348);
    self->v32 = READ(D_003F9350);
    self->v34 = READ(D_003F9358);
    self->v36 = READ(D_003F9360);
    self->v38 = READ(D_003F9368);
    self->v3A = READ(D_003F9370);
    self->v3C = READ(D_003F9378);
    self->v40 = READ(D_003F9380);
    *(Tag *)key = *(Tag *)D_003F9388;
    lib_strcat(key, num);
    self->flags |= FUN_00188b10(obj, key, 0) != 0;
    *(Tag *)key = *(Tag *)D_003F9390;
    lib_strcat(key, num);
    self->flags |= FUN_00188b10(obj, key, 0) ? 2 : 0;
    self->vB4 = READ(D_003F9398);
    FUN_00265410(self);
}
