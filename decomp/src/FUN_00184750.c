/* FUN_00184750: empacota em dst (cabecalho + bloco principal + bloco extra) subindo o nivel ate caber em max; devolve o tamanho. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    u16 objects;
    u16 one;
    s32 offset;
    char data[1];
} Pack;

extern char *D_003FAF7C;
extern char *D_003FAF80;
extern s32 FUN_00184da8(char *out, s32 size, s32 *count, s32 level, s32 *limit, s32 *err);
extern void *lib_memcpy(void *dst, const void *src, s32 n);

s32 FUN_00184750(char *dst, s32 max) {
    char out[0xAFC8];
    char extra[0x1388];
    s32 count;
    s32 limit;
    s32 err;
    s32 level;
    s32 n;
    s32 need;
    s32 len;
    s32 used;
    char *p;
    Pack *h;
    char *buf;
    s32 size;

    h = (Pack *)dst;
    buf = out;
    asm("" : "=r"(buf) : "0"(buf), "r"(h));
    asm("" : "=r"(h) : "0"(h));
    size = 0xAFC8;
    asm("" : "=r"(size) : "0"(size));
    asm("" : "=r"(buf) : "0"(buf));
    asm("");
    dst += 8;
    level = -1;
    asm("" : "=r"(buf) : "0"(buf));

    do {
        do {
            level++;
            err = 0;
            D_003FAF80 = extra;
            D_003FAF7C = extra;
            limit = 0;
            n = FUN_00184da8(buf, size, &count, level, &limit, &err);
        } while (n == -1);
        if (size < n) {
            return -2;
        }
        len = D_003FAF80 - D_003FAF7C;
        if (len >= 0x1388) {
            return -2;
        }
        need = len + 8;
    } while (max < n + need && !(limit < level));
    if (limit != 0 && level >= limit) {
        return -1;
    }
    used = D_003FAF80 - D_003FAF7C;
    lib_memcpy(dst, buf, n);
    lib_memcpy(dst + n, extra, used);
    h->objects = count;
    h->offset = n + 8;
    h->one = 1;
    p = (char *)h + h->offset;
    D_003FAF7C = p;
    D_003FAF80 = p + used;
    while ((D_003FAF80 - (char *)h) & 3) {
        D_003FAF80++;
    }
    return D_003FAF80 - (char *)h;
}
