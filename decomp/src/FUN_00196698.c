#include "../include/function_names.h"
extern char D_003B7038[];
extern void lib_vsnprintf(void *, int, const char *, void *);
extern float FUN_0031c6e8(void);
struct O { char pad[0x84]; float t; char *vt; };

struct O *AutoTimer_construct(struct O *o, const char *fmt, ...)
{
#ifdef __mips__
    void *ap = (char *)__builtin_next_arg(fmt) - 0x30;
#else
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
#endif
    o->vt = D_003B7038;
    lib_vsnprintf(o, 0x7F, fmt, ap);
    o->t = FUN_0031c6e8();
    return o;
}
