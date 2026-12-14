typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;

struct VE { s16 d; s16 i; void *f; };

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

s32 FUN_002ca670(void *o)
{
    void *a = VCALL(PFP, o, 0x120);
    void *b = VCALL(PFP, a, 0x48);
    s32 r = VCALL(PFI, b, 0x50);

    s32 m = r & 0x100;

    return m != 0;
}
