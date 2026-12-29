/* FUN_00173e90: monta o pacote VIF (matriz e cores) de um objeto na posição dada */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { f32 m[3][4]; } Mtx;
typedef struct Xform { f32 pad[3]; f32 t[3]; } Xform;
typedef struct Col { s16 v[4]; } Col;

extern s16 D_003FADB8, D_003FADBA, D_003FADBC, D_003FADBE;
extern Col D_003FADC0, D_003FADC8;
extern V3 D_005760E8;
extern Xform D_00576068;
extern void *D_003F7368;
asm(".extern D_003F7368, 4");
extern f32 visibility_at(void *, V3 *);

static inline void set16(u8 *d, s32 v)
{
    *(s16 *)d = v;
}

/* No EE a struct por valor chega como ponteiro, e quem chama passa um ponteiro; no i386 ela iria na pilha. */
#ifdef __mips__
void FUN_00173e90(u8 **cur, V3 pos, f32 scale)
{
#else
void FUN_00173e90(u8 **cur, V3 *at, f32 scale)
{
    V3 pos = *at;
#endif
    Mtx *m;
    Col *c;
    s32 i;
    f32 f;
    u8 *p;
    s16 *s;
    f32 *r;

    p = *cur;
    *(u32 *)p = 0x6C03C000;
    p += 4;
    *cur = p + 0x30;
    *(u32 *)(p + 0x30) = 0x14000010;
    *cur = p + 0x34;
    *(u32 *)(p + 0x34) = 0x6D058000;
    *cur = p + 0x58;
    set16(p + 0x58, D_003FADB8);
    *cur = p + 0x5a;
    set16(p + 0x5a, D_003FADBA);
    *cur = p + 0x5c;
    set16(p + 0x5c, D_003FADBC);
    *cur = p + 0x5e;
    set16(p + 0x5e, D_003FADBE);
    *cur = p + 0x60;
    *(u32 *)(p + 0x60) = 0x14000024;
    *cur = p + 0x64;
    m = (Mtx *)p;
    c = (Col *)(p + 0x38);
    r = m->m[0];
    s = c->v;
    for (i = 1; i >= 0; i--) {
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;
        s += 4;
        r[0] = 0.0f;
        r[4] = 0.0f;
        r[8] = 0.0f;
        r++;
    }
    m->m[0][2] = D_005760E8.x;
    m->m[1][2] = D_005760E8.y;
    m->m[2][2] = D_005760E8.z;
    c[2].v[0] = D_003FADC8.v[0];
    c[2].v[1] = D_003FADC8.v[1];
    c[2].v[2] = D_003FADC8.v[2];
    c[2].v[3] = D_003FADC8.v[3];
    *(&m->m[0][0] + 3) = D_00576068.t[0];
    *(&m->m[0][0] + 7) = D_00576068.t[1];
    *(&m->m[0][0] + 11) = D_00576068.t[2];
    f = visibility_at(D_003F7368, &pos) * scale;
    c[3].v[0] = D_003FADC0.v[0] * f;
    c[3].v[1] = D_003FADC0.v[1] * f;
    c[3].v[2] = D_003FADC0.v[2] * f;
    c[3].v[3] = D_003FADC0.v[3] * f;
}
