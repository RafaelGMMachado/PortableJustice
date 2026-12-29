/* Le um valor do armazenamento e devolve a versao em texto (D_005743A8 e o buffer). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    u32 type;
    f32 number;
    void *ptr;
} Value;
typedef struct { s16 delta; s16 pad; Value *(*fn)(void *self, s32 *a, s32 *b, s32 *c, s32 d); } GetSlot;
typedef struct { u8 pad00[0x28]; GetSlot get; } StoreVtbl;
typedef struct { StoreVtbl *vtbl; } Store;

extern char D_005743A8[];
extern char D_003F7520[];
extern char D_003F7528[];
extern char D_003CCBB8[];

void lib_sprintf(char *dst, char *fmt, ...);
f64 lib_fptodp(f32 x);
void debug_print(s32 level, char *fmt, ...);

char *GadsManagerImpl_v14(Store *store, s32 *a, s32 *b, s32 *c, s32 *type)
{
    Value *v = store->vtbl->get.fn((u8 *)store + store->vtbl->get.delta, a, b, c, 1);
    char *out = D_005743A8;

    if (v == 0) {
        if (type != 0) {
            *type = 5;
        }
        return 0;
    }
    if (type != 0) {
        *type = v->type;
    }
    switch (v->type) {
    case 2:
        out = *(char **)v->ptr;
        break;
    case 3: {
        u16 *p = *(u16 **)v->ptr;
        s32 i = 0;

        D_005743A8[0] = *p;
        p++;
        if (*p != 0) {
            do {
                if (++i >= 0x40) {
                    break;
                }
                D_005743A8[i] = *p;
                p++;
            } while (*p != 0);
        }
        D_005743A8[i] = 0;
        break;
    }
    case 1:
        if ((f32)(s32)v->number == v->number) {
            lib_sprintf(out, D_003F7520, (s32)v->number);
        } else {
            lib_sprintf(out, D_003F7528, lib_fptodp(v->number));
        }
        break;
    case 0:
        *out = 0;
        break;
    case 4:
    case 5:
    default:
        out = 0;
        debug_print(0x1000, D_003CCBB8, *b, *c, *a);
        break;
    }
    return out;
}
