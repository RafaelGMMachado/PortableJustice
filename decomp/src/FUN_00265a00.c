/* FUN_00265a00: le campos nomeados (com sufixo do indice) dos dados do objeto (hipotese: atributos de um personagem). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Self {
    s32 p0;
    char handle[8];             /* 0x004 */
    s8 index;                   /* 0x00C */
    char pad0D[3];
    s32 has_a;                  /* 0x010 */
    s32 has_b;                  /* 0x014 */
    char pad18[0x44];
    s32 v5c;                    /* 0x05C */
    s32 v60;                    /* 0x060 */
    s32 v64;                    /* 0x064 */
    s32 v68;                    /* 0x068 */
    s16 v6c;                    /* 0x06C */
    s16 v6e;                    /* 0x06E */
    s16 v70;                    /* 0x070 */
    s16 v72;                    /* 0x072 */
    s16 v74;                    /* 0x074 */
    s16 v76;                    /* 0x076 */
    s16 v78;                    /* 0x078 */
    s16 v7a;                    /* 0x07A */
    s32 v7c;                    /* 0x07C */
    s32 v80;                    /* 0x080 */
    s32 v84;                    /* 0x084 */
    char pad88[4];
    u8 v8c;                     /* 0x08C */
} Self;

#define NAME(sym, n) extern unsigned char sym[] __attribute__((aligned(n)))

NAME(D_003E2D70, 8);
NAME(D_003F9290, 8);
NAME(D_003F93A0, 4);
NAME(D_003F93A8, 4);
NAME(D_003F93B0, 4);
NAME(D_003F93B8, 4);
NAME(D_003F93C0, 4);
NAME(D_003F93C8, 4);
NAME(D_003F93D0, 4);
NAME(D_003F93D8, 4);
NAME(D_003F93E0, 4);
NAME(D_003F93E8, 4);
NAME(D_003F93F0, 4);
NAME(D_003F93F8, 4);
NAME(D_003F9400, 4);
NAME(D_003F9408, 4);
NAME(D_003F9410, 4);
NAME(D_003F9418, 4);
NAME(D_003F9420, 4);

extern void *handle_target(void *handle);
extern void lib_sprintf(char *out, const void *fmt, s32 value);
extern void lib_strcat(char *dst, const char *src);
extern s32 FUN_00188b10(void *data, const char *name, s32 def);

#define COPY4(n) (*(u32 *)key = *(const u32 *)(n))
#define COPY6(n) (COPY4(n), *(u16 *)(key + 4) = *(const u16 *)((n) + 4))
#define COPY5(n) (COPY4(n), *(u8 *)(key + 4) = *(const u8 *)((n) + 4))
#define COPY13(n) __builtin_memcpy(key, n, 13)
#define QUERY(copy, name) (copy(name), FUN_00374ca4(key, suffix), FUN_00188b10(data, key, 0))

void FUN_00265a00(Self *self)
{
    char suffix[16];
    char key[32];
    void *data;

    data = handle_target(self->handle);
    if (self->index >= 0)
        lib_sprintf(suffix, D_003F9290, self->index);
    else
        suffix[0] = 0;
    if (QUERY(COPY13, D_003E2D70)) {
        self->has_a = 1;
        self->v5c = QUERY(COPY6, D_003F93A0);
        self->v60 = QUERY(COPY6, D_003F93A8);
        self->v64 = QUERY(COPY4, D_003F93B0);
        self->v68 = QUERY(COPY4, D_003F93B8);
        self->v6c = QUERY(COPY4, D_003F93C0);
        self->v6e = QUERY(COPY4, D_003F93C8);
        self->v70 = QUERY(COPY4, D_003F93D0);
        self->v72 = QUERY(COPY4, D_003F93D8);
        if (self->v5c > 300)
            self->v5c = 300;
        if (self->v5c < 0)
            self->v5c = 0;
        if (self->v60 > 300)
            self->v60 = 300;
        if (self->v60 < 0)
            self->v60 = 0;
    }
    if (QUERY(COPY5, D_003F93E0)) {
        self->has_b = 1;
        self->v74 = QUERY(COPY4, D_003F93E8);
        self->v76 = QUERY(COPY4, D_003F93F0);
        self->v78 = QUERY(COPY4, D_003F93F8);
        self->v7a = QUERY(COPY4, D_003F9400);
        self->v7c = QUERY(COPY4, D_003F9408);
        self->v80 = QUERY(COPY4, D_003F9410);
        self->v84 = QUERY(COPY4, D_003F9418);
    }
    self->v8c = QUERY(COPY4, D_003F9420);
}
