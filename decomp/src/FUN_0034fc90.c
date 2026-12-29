#include "../include/function_names.h"
#include "../include/common.h"

/* printf interno da biblioteca da Sony: cada caractere sai por put(ctx, &max, c). */

#ifdef __mips__
typedef char *va_list;
#define va_arg(ap, type) (*(type *)(((ap) += 8) - 8))
#define VA_SHORT(ap) va_arg(ap, s16)
#define VA_USHORT(ap) va_arg(ap, u16)
#define VA_CHAR(ap) va_arg(ap, s8)
#else
typedef __builtin_va_list va_list;
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#define VA_SHORT(ap) ((s16)va_arg(ap, s32))
#define VA_USHORT(ap) ((u16)va_arg(ap, s32))
#define VA_CHAR(ap) ((s8)va_arg(ap, s32))
#endif

#define F_LEFT 0x1
#define F_PLUS 0x2
#define F_ZERO 0x4
#define F_SPACE 0x8
#define F_ALT 0x10
#define F_PREC 0x20
#define F_LONG 0x40
#define F_SHORT 0x80
#define F_CHAR 0x100

#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')

typedef s32 (*PutFn)(void *ctx, u32 *max, s32 c);

extern const char D_003F0020[]; /* "0123456789abcdef" */
extern const char D_003F0038[]; /* "0123456789ABCDEF" */

f32 lib_dptofp(f64 d);                                 /* double -> float */
f64 lib_fptodp(f32 f);                                 /* float -> double */
s32 FUN_0034fab8(PutFn put, void *ctx, u32 *max, f64 d); /* imprime um double */
s64 FUN_0037f1c0(s64 a, s64 b);                          /* a / b */
s64 FUN_0037fa00(s64 a, s64 b);                          /* a % b */
u64 FUN_00380068(u64 a, u64 b);                          /* a / b sem sinal */
u64 FUN_00380638(u64 a, u64 b);                          /* a % b sem sinal */

s32 FUN_0034fc90(PutFn put, void *ctx, u32 max, const char *fmt, va_list ap) {
    char buf[32];
    char pre[32];
    char *end = &buf[31];
    s32 flags;
    s32 width;
    s32 prec;
    s32 prelen;
    s32 total = 0;
    s32 n;
    s32 len;
    u64 v;
    char pad;
    char *p;
    char *s;
    const char *digits;

    while (*fmt) {
        flags = 0;
        width = 0;
        prec = 0;
        prelen = 0;
        if (*fmt == '%') {
        next:
            fmt++;
            switch (*fmt) {
            case '-':
                flags |= F_LEFT;
                goto next;
            case '+':
                flags |= F_PLUS;
                goto next;
            case '0':
                flags |= F_ZERO;
                goto next;
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                n = 0;
                do {
                    n = 10 * n + (*fmt++ - '0');
                } while (IS_DIGIT(*fmt));
                width = n;
                if (*fmt == 0)
                    break;
                fmt--;
                goto next;
            case '.':
                fmt++;
                flags |= F_PREC;
                if (*fmt == '*') {
                    n = va_arg(ap, s32);
                    prec = n < -1 ? -1 : n;
                    goto next;
                }
                n = 0;
                while (IS_DIGIT(*fmt)) {
                    n = 10 * n + (*fmt++ - '0');
                }
                prec = n < -1 ? -1 : n;
                if (*fmt == 0)
                    break;
                fmt--;
                goto next;
            case ' ':
                flags |= F_SPACE;
                goto next;
            case '#':
                flags |= F_ALT;
                goto next;
            case 'l':
                flags |= F_LONG;
                goto next;
            case 'h':
                flags |= F_SHORT;
                goto next;
            case 'o': {
                if (flags & F_LONG)
                    v = va_arg(ap, u64);
                else if (flags & F_SHORT)
                    v = VA_USHORT(ap);
                else
                    v = va_arg(ap, u32);
                p = end;
                if (v == 0) {
                    if (!(flags & F_PREC) || prec != 0)
                        *p-- = '0';
                } else {
                    do {
                        *p-- = (v & 7) + '0';
                        v >>= 3;
                    } while (v);
                    if (flags & F_ALT)
                        *p-- = '0';
                }
                s = p + 1;
                len = end - p;
                goto print;
            }
            case 'x':
                digits = D_003F0020;
                if (flags & F_ALT) {
                    pre[0] = '0';
                    pre[1] = 'x';
                    prelen = 2;
                }
                goto hex;
            case 'X':
                digits = D_003F0038;
                if (flags & F_ALT) {
                    pre[0] = '0';
                    pre[1] = 'X';
                    prelen = 2;
                }
            hex: {
                if (flags & F_LONG)
                    v = va_arg(ap, u64);
                else if (flags & F_SHORT)
                    v = VA_USHORT(ap);
                else
                    v = va_arg(ap, u32);
                p = end;
                if (v == 0) {
                    prelen = 0;
                    if (!(flags & F_PREC) || prec != 0)
                        *p-- = '0';
                } else {
                    do {
                        *p-- = digits[(s32)(v & 0xF)];
                        v >>= 4;
                    } while (v);
                }
                s = p + 1;
                len = end - p;
                goto print;
            }
            case 'd':
            case 'i': {
                if (flags & F_LONG)
                    v = va_arg(ap, s64);
                else if (flags & F_SHORT)
                    v = VA_SHORT(ap);
                else
                    v = va_arg(ap, s32);
                p = end;
                if ((s64)v >= 0) {
                    if (flags & F_PLUS) {
                        pre[0] = '+';
                        prelen = 1;
                    } else if (flags & F_SPACE) {
                        pre[0] = ' ';
                        prelen = 1;
                    }
                } else {
                    pre[0] = '-';
                    prelen = 1;
                }
                if (v == 0) {
                    if (!(flags & F_PREC) || prec != 0)
                        *p-- = '0';
                } else {
                    v = (s64)v > -1 ? v : -v;
                    while (v) {
                        *p-- = FUN_0037fa00(v, 10) + '0';
                        v = FUN_0037f1c0(v, 10);
                    }
                }
                s = p + 1;
                len = end - p;
                goto print;
            }
            case 'u': {
                if (flags & F_LONG)
                    v = va_arg(ap, u64);
                else if (flags & F_SHORT)
                    v = VA_USHORT(ap);
                else
                    v = va_arg(ap, u32);
                p = end;
                if (v == 0) {
                    if (!(flags & F_PREC) || prec != 0)
                        *p-- = '0';
                } else {
                    do {
                        *p-- = FUN_00380638(v, 10) + '0';
                        v = FUN_00380068(v, 10);
                    } while (v);
                }
                s = p + 1;
                len = end - p;
                goto print;
            }
            case 'e':
            case 'f': {
                f32 f = lib_dptofp(va_arg(ap, f64));
                if (f == 0.0f)
                    total += put(ctx, &max, '0');
                else
                    total += FUN_0034fab8(put, ctx, &max, lib_fptodp(f));
                break;
            }
            case 's': {
                char *str = va_arg(ap, char *);
                if (str == 0) {
                    put(ctx, &max, '(');
                    put(ctx, &max, 'n');
                    put(ctx, &max, 'u');
                    put(ctx, &max, 'l');
                    put(ctx, &max, 'l');
                    put(ctx, &max, ')');
                    break;
                }
                p = str;
                if (flags & F_PREC) {
                    for (n = 0; n < prec; n++)
                        if (*p++ == 0)
                            break;
                    len = n;
                } else {
                    for (len = 0; *p; p++)
                        len++;
                }
                s = str;
                goto print;
            }
            case 'c': {
                v = VA_CHAR(ap);
                p = end;
                *p-- = v;
                flags |= F_CHAR;
                prec = 1;
                s = p + 1;
                len = end - p;
                goto print;
            }
            case 'p': {
                v = va_arg(ap, u32);
                digits = D_003F0020;
                p = end;
                if (v == 0) {
                    if (!(flags & F_PREC) || prec != 0)
                        *p-- = '0';
                } else {
                    do {
                        *p-- = digits[(s32)(v & 0xF)];
                        v >>= 4;
                    } while (v);
                }
                pre[0] = '0';
                pre[1] = 'x';
                prelen = 2;
                s = p + 1;
                len = end - p;
                goto print;
            }
            default:
                if (*fmt == 0)
                    break;
                p = end;
                *p-- = *fmt;
                flags |= F_CHAR;
                prec = 1;
                s = p + 1;
                len = end - p;
            print:
                if (len < prec)
                    prec -= len;
                else
                    prec = 0;
                width = width - len - prelen - prec;
                p = s + len;
                if (flags & F_CHAR) {
                    pad = ' ';
                    if ((flags & F_ZERO) && width > 0)
                        pad = '0';
                } else {
                    pad = ' ';
                    if ((flags & (F_ZERO | F_PREC)) == F_ZERO && width > 0)
                        pad = '0';
                }
                if (flags & F_LEFT) {
                    for (n = 0; n < prelen; n++)
                        total += put(ctx, &max, pre[n]);
                    for (n = 0; n < prec; n++)
                        total += put(ctx, &max, '0');
                    while (s < p)
                        total += put(ctx, &max, *s++);
                    for (n = 0; n < width; n++)
                        total += put(ctx, &max, ' ');
                } else if (flags & F_ZERO) {
                    if (pad == '0') {
                        for (n = 0; n < prelen; n++)
                            total += put(ctx, &max, pre[n]);
                        for (n = 0; n < width; n++)
                            total += put(ctx, &max, pad);
                    } else {
                        for (n = 0; n < width; n++)
                            total += put(ctx, &max, pad);
                        for (n = 0; n < prelen; n++)
                            total += put(ctx, &max, pre[n]);
                    }
                    for (n = 0; n < prec; n++)
                        total += put(ctx, &max, '0');
                    while (s < p)
                        total += put(ctx, &max, *s++);
                } else {
                    for (n = 0; n < width; n++)
                        total += put(ctx, &max, pad);
                    for (n = 0; n < prelen; n++)
                        total += put(ctx, &max, pre[n]);
                    for (n = 0; n < prec; n++)
                        total += put(ctx, &max, '0');
                    while (s < p)
                        total += put(ctx, &max, *s++);
                }
                break;
            }
        } else if (*fmt != 0) {
            total += put(ctx, &max, *fmt);
        }
        if (*fmt)
            fmt++;
    }
    put(ctx, &max, 0);
    return total;
}
