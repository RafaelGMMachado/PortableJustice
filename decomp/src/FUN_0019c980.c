/* Acha um public do script pelo nome e monta o objeto de retorno. Nomes são hipóteses. */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

struct FUN_0019c980_Self;

struct FUN_0019c980_VEntry {
    s16 delta;
    s16 index;
    s32 (*fn)();
};

struct FUN_0019c980_VTable {
    u8 pad00[0x38];
    struct FUN_0019c980_VEntry ready;  /* 0x38 */
};

struct FUN_0019c980_Self {
    struct FUN_0019c980_VTable *vtbl; /* 0x00 */
    u8 pad04[4];
    u8 amx[0xF8];                     /* 0x08 */
};

extern void FUN_00380ec0(s32 type, const char *message, ...);
extern s32 FUN_00323598(void *amx, const char *name, s32 *index);
extern void FUN_0019d070(void *ret, struct FUN_0019c980_Self *self, s32 index);
extern const char D_003D2818[];

void *FUN_0019c980(void *ret, struct FUN_0019c980_Self *self, const char *name)
{
    s32 index[1];  /* vetor de 1: com escalar, `name` perde o s0 */

    index[0] = 0x7FFFFFFF;
    if (self->vtbl->ready.fn((u8 *)self + self->vtbl->ready.delta) != 0 && name != 0) {
        FUN_00323598(self->amx, name, index);
        if (index[0] == 0x7FFFFFFF)
            FUN_00380ec0(4, D_003D2818, name);
    }
    FUN_0019d070(ret, self, index[0]);
    return ret;
}
