#include "../include/common.h"

#ifdef __mips__
typedef char *va_list;
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 56) /* 7 registradores variáveis (a1-a3, t0-t3) */
#define va_end(ap) ((void)0)
#else
typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_end(ap) __builtin_va_end(ap)
#endif

typedef struct {
    s32 count;
} Ctx;

typedef void (*PutFn)(void *ctx, s32 c);

void FUN_003509a8(void *ctx, s32 c);
s32 FUN_00353bb8(void);
void FUN_00353c08(void);
void FUN_0034fc90(PutFn put, void *ctx, u32 max, const char *fmt, va_list ap);

void FUN_00350a48(const char *fmt, ...) {
    Ctx ctx;
    va_list ap;
    s32 intr;

    ctx.count = 0;
    intr = FUN_00353bb8();
    va_start(ap, fmt);
    FUN_0034fc90(FUN_003509a8, &ctx, 0xFFFFFFFF, fmt, ap);
    va_end(ap);
    if (intr != 0)
        FUN_00353c08();
}
