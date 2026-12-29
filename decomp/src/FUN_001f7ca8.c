typedef int s32;
typedef int s64 __attribute__((mode(DI)));
struct O { char pad[0x10]; s32 f10; char pad2[0x124]; void *f138; };
s64 FUN_0017d9b0(void *, s32);
void FUN_0017d850(void *, s64, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }

void FUN_001f7ca8(struct O *o) {
    if (o->f138) {
        s32 x0, y0, z0, x1, y1, z1;
        s32 dx, dy, dz;
        FUN_0017d850(o->f138, FUN_0017d9b0(o->f138, 0), &x0, &y0, &z0, &x1, &y1, &z1);
        dx = x1 - x0;
        dy = y1 - y0;
        dz = z1 - z0;
        o->f10 = *imax(&dx, imax(&dy, &dz));
    } else {
        o->f10 = 0;
    }
}
