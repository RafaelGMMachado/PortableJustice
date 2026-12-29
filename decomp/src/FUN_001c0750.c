/* FUN_001c0750: cria a capa (fita de Bezier, FUN_00112988) do personagem conforme a raca: escolhe a malha
 * capeN.vif/capeN.tex e as medidas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;
typedef struct Cape {
    char p000[0x3D0];
    char *vt;               /* 0x3D0 */
    char p3D4[0xC];
} Cape;                     /* 0x3E0 */

extern char D_003C6F48[], D_003D7390[], D_003D73A0[], D_003D73B0[], D_003D73C0[], D_003D7430[], D_003F87B0[];
extern void *lib_memset(void *, s32, u32);
extern u32 lib_strlen(const char *);
extern char *lib_strncpy(char *, const char *, u32);
extern char *lib_strcat(char *, const char *);
extern s32 lib_sprintf(char *, const char *, ...);
extern s32 lib_strcasecmp(const char *, const char *);
extern s32 debug_print(s32, const char *, ...);
extern void FUN_00143018(Mat34 *, V3 *, s16);
extern s32 FUN_001c0210(s32);
extern char *lump_get_entry(char *, char *, s32);
extern void *FUN_0017c778(u32);
extern Cape *ClothBase_construct(Cape *, char *, char *, const Mat34 *, const V3 *, const V3 *, const V3 *,
                          const V3 *, u32, u32, const V3 *, f32, f32, f32, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline Cape *cape_ctor(Cape *self, char *vif, char *tex, const Mat34 *m, const V3 *p0, const V3 *p1,
                              const V3 *p2, const V3 *p3, u32 n, u32 rows, const V3 *v, f32 dx, f32 dz, f32 a, f32 b)
{
    ClothBase_construct(self, vif, tex, m, p0, p1, p2, p3, n, rows, v, dx, dz, a, b);
    self->vt = D_003C6F48;
    return self;
}

Cape *FUN_001c0750(char *name, u32 race, const V3 *pos, s16 angle)
{
    Mat34 mat;
    Mat34 *m = &mat;
    char base[0x20];
    V3 p3, p1, p2, p0;
    char vifName[0x10], texName[0x10];
    V3 v;
    Cape *cape = 0;
    u32 n = 16;
    u32 rows = 16;
    char *vif, *tex;
    f32 dx, dz, g;

    lib_memset(m, 0, sizeof(*m));
    lib_memset(base, 0, sizeof(base));
    lib_strncpy(base, name, lib_strlen(name) - 3);
    lib_strcat(base, D_003F87B0);
    p3 = *pos;
    FUN_00143018(m, &p3, angle);
    v3_set(&p3, 0.0f, -8.0f, 65.0f);
    v3_set(&p1, -3.0f, 2.5f, 64.5f);
    v3_set(&p2, -3.0f, 2.5f, 64.5f);
    v3_set(&p0, 6.0f, 8.0f, 64.0f);
    if (!(race == 3 && lib_strcasecmp(name, D_003D7390))) {
        if (race == 6) {
            if (FUN_001c0210(6) < 2) {
                n = 8;
                rows = 8;
            }
        } else if (race == 13) {
            n = 8;
            rows = 8;
        }
    }
    lib_sprintf(vifName, D_003D73A0, n);
    lib_sprintf(texName, D_003D73B0, n);
    vif = lump_get_entry(name, vifName, 1);
    if (vif) {
        tex = lump_get_entry(name, texName, 1);
        if (tex) {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            switch (race) {
            case 0:
                dx = 31.5f / (n - 1);
                dz = 2.70001411f;
                g = -25.0f;
                break;
            case 2:
                dx = 31.5f / (n - 1);
                dz = 2.7f;
                g = -25.0f;
                break;
            case 1:
                dx = 31.5f / (n - 1);
                dz = 2.7f;
                g = -25.0f;
                break;
            case 6:
                dx = 20.5f / (n - 1);
                dz = 2.7f;
                g = -25.0f;
                break;
            case 12:
                dx = 25.5000801f / (n - 1);
                dz = 1.80000198f;
                g = -25.0f;
                break;
            case 13:
                dx = 14.9999876f / (n - 1);
                dz = 2.9999969f;
                g = -25.0f;
                break;
            default:
                if (race != 3) debug_print(0x1000, D_003D73C0, race);
                if (lib_strcasecmp(name, D_003D7430)) {
                    dx = 12.5010061f / (n - 1);
                    dz = 0.629998982f;
                    g = -15.2549543f;
                } else {
                    dx = 20.0f / (n - 1);
                    dz = 1.5f;
                    g = -25.0f;
                }
                break;
            }
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            asm("");    /* mantem os zeros antes da chamada do operador new (3 diferencas sem ele) */
            cape = cape_ctor(FUN_0017c778(sizeof(Cape)), vif, tex, m, &p0, &p1, &p2, &p3, n, rows, &v, dx, dz, g,
                             0.985f);
        }
    }
    return cape;
}
