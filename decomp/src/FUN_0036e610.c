#include "../include/function_names.h"
#include "../include/common.h"

struct exception {
    s32 type;
    const char *name;
    f64 arg1;
    f64 arg2;
    f64 retval;
    s32 err;
};

extern const s32 D_003F59E0;
extern const char D_003F4D80[];
extern const f64 D_003F4D88[];
f64 lib_fptodp(f32 x);
f32 lib_dptofp(f64 x);

f32 FUN_00371cb8(f32 x);
s32 FUN_003747a0(f32 x);
s32 FUN_003740d0(struct exception *exc);
s32 *FUN_003749a0(void);

f32 lib_sqrtf(f32 x) {
    struct exception exc;
    f32 z;

    z = FUN_00371cb8(x);
    if (D_003F59E0 == -1 || FUN_003747a0(x))
        return z;
    if (x < (f32)0.0) {
        exc.type = 1;
        exc.name = D_003F4D80;
        exc.err = 0;
        exc.arg1 = exc.arg2 = lib_fptodp(x);
        if (D_003F59E0 == 0)
            exc.retval = 0.0;
        else
            exc.retval = D_003F4D88[0];
        if (D_003F59E0 == 2)
            *FUN_003749a0() = 33;
        else if (!FUN_003740d0(&exc))
            *FUN_003749a0() = 33;
        if (exc.err != 0)
            *FUN_003749a0() = exc.err;
        return lib_dptofp(exc.retval);
    }
    return z;
}
