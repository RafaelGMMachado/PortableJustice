/* FUN_0010f230: carrega no menu de selecao o heroi `id` do lado `slot` (buffer duplo): modelo, textura,
 * animacao, extras e capa, e roda 30 passos da capa para ela assentar. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Ang2 { s16 a[2]; } Ang2;
typedef struct Mixer { char p[0x28]; } Mixer;
typedef struct Model Model;
typedef struct Entry { s32 f0; void *data; } Entry;

typedef struct Cape Cape;
typedef struct CapeVT {
    char p0[0x10];
    s16 d;
    s16 i;
    void (*del)(void *, s32);   /* 0x10: destrutor */
} CapeVT;
struct Cape {
    char p0[0x390];
    V3 v390;                    /* 0x390 */
    char p39C[0x1C];
    f32 f3B8;                   /* 0x3B8 */
    char p3BC[0x14];
    CapeVT *vt;                 /* 0x3D0 */
};

extern const char D_003C9AE8[], D_003C9B10[], D_003C9B20[], D_003C9B30[], D_003C9B40[], D_003C9B50[];
extern Ang2 D_003F6E20[];
extern const char D_003F6E28[], D_003F6E30[];
extern s32 D_003FA1A8;
extern s32 D_003FA940[2];
extern Mixer D_004BFD80[][4];
extern void *D_004BFF80[];
extern u64 D_004BFFC0[][4];
extern s32 D_004C0000[][4];
extern s16 D_004C0020[][4];
extern s16 D_004C0030[][4];
extern f32 D_004C0040[][4];
extern Model *D_004C0060[][4];
extern void *D_004C0080[][4];
extern void *D_004C00A0[][4];
extern void *D_004C00C0[][4];
extern Cape *D_004C00E0[][4];
extern s32 D_004C0100[][4];

extern void FUN_00106a88(f32, Mixer *, void *, s32);
extern void FUN_00108588(Mixer *, s32);
extern s32 FUN_001105a0(void);
extern s32 FUN_001105c0(s32);
extern void FUN_00112e30(Cape *);
extern void FUN_00113170(Cape *, f32);
extern Entry *lump_find_entry(void *, const char *, s32);
extern void *lump_get_entry(const char *, const char *, s32);
extern u64 FUN_0017d9b0(Model *, s32);
extern const char *FUN_001bf978(const char *, s32, s32, s32);
extern Cape *FUN_001c0750(const char *, u32, const V3 *, s16);
extern void FUN_001c8d90(Cape *, Model *, Mixer *, void *, V3 *, s16, s32, f32);
extern void *lib_memset(void *, s32, u32);
extern char *lib_strcat(char *, const char *);
extern u32 lib_strlen(const char *);
extern char *lib_strncpy(char *, const char *, u32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

void FUN_0010f230(s32 slot, s32 id)
{
    Ang2 ang;
    V3 pos[2];
    char file[16];
    V3 v;
    const char *name;
    s32 n;
    s32 len;
    s32 i;
    Cape *cape;
    Cape *old;
    f32 w;

    if (FUN_001105c0(id))
        return;
    n = D_003FA940[slot];
    ang = D_003F6E20[0];
    D_004C0020[slot][n] = ang.a[slot];
    D_004C0030[slot][n] = 0;
    if (D_004C0000[slot][n] == id)
        return;
    v3_set(&pos[0], -85.0f, 206.0f, -53.0f);
    v3_set(&pos[1], 86.0f, 206.0f, -53.0f);
    pos[0].x -= 2.5f;
    pos[1].x += 2.5f;
    pos[0].z += 2.5f;
    pos[1].z += 2.5f;
    if (id == 3 && FUN_001105a0() == 11)
        name = D_003C9AE8;
    else
        name = FUN_001bf978(0, id, 0, 0);
    len = lib_strlen(name);
    if (D_003FA1A8) {
        pos[0].x -= 10.0f;
        pos[1].x += 10.0f;
        pos[0].y += 7.5f;
        pos[1].y += 7.5f;
    }
    lib_memset(file, 0, 16);
    lib_strncpy(file, name, len - 3);
    lib_strcat(file, D_003F6E28);
    D_004C0060[slot][n] = lump_find_entry(D_004BFF80[id], file, 1)->data;
    lib_memset(file, 0, 16);
    lib_strncpy(file, name, len - 3);
    lib_strcat(file, D_003F6E30);
    D_004C0080[slot][n] = lump_find_entry(D_004BFF80[id], file, 1)->data;
    FUN_00108588(&D_004BFD80[slot][n], -1);
    FUN_00106a88(0.1f, &D_004BFD80[slot][n], lump_find_entry(D_004BFF80[id], D_003C9B10, 1)->data, 0x1001);
    D_004C00A0[slot][n] = 0;
    D_004C00C0[slot][n] = 0;
    if (id == 3) {
        D_004BFFC0[slot][n] = FUN_0017d9b0(D_004C0060[slot][n], 0);
        D_004C00A0[slot][n] = lump_get_entry(name, D_003C9B20, 1);
        D_004C00C0[slot][n] = lump_get_entry(name, D_003C9B30, 1);
    } else if (id == 6) {
        D_004BFFC0[slot][n] = FUN_0017d9b0(D_004C0060[slot][n], 1);
        D_004C00A0[slot][n] = lump_get_entry(name, D_003C9B40, 1);
        D_004C00C0[slot][n] = lump_get_entry(name, D_003C9B50, 1);
    } else if (id == 11) {
        D_004BFFC0[slot][n] = FUN_0017d9b0(D_004C0060[slot][n], 4);
    } else {
        D_004BFFC0[slot][n] = FUN_0017d9b0(D_004C0060[slot][n], 0);
    }
    old = D_004C00E0[slot][n];
    if (old) {
        FUN_00113170(old, D_004C0040[slot][n]);
        FUN_00112e30(old);
        old->vt->del((char *)old + old->vt->d, 3);
    }
    cape = FUN_001c0750(name, id, &pos[slot], ang.a[slot]);
    D_004C00E0[slot][n] = cape;
    old = cape;
    if (cape) {
        w = cape->f3B8;
        D_004C0040[slot][n] = w;
        D_004C0100[slot][n] = 0;
        if (id == 2)
            FUN_00113170(cape, w + 0.95f);
        else if (id == 12)
            FUN_00113170(cape, w + 0.5f);
        else
            FUN_00113170(cape, w + 0.45f);
        if (id == 2) {
            v3_set(&v, 0.15f, 0.15f, 0.15f);
            old->v390 = v;
        } else if (id == 1) {
            v3_set(&v, 0.04f, 0.04f, 0.04f);
            old->v390 = v;
        } else if (id == 12) {
            v3_set(&v, 0.04f, 0.2f, 0.15f);
            old->v390 = v;
        } else {
            v3_set(&v, 0.1f, 0.1f, 0.1f);
            old->v390 = v;
        }
        FUN_00112e30(cape);
        for (i = 0; i < 30; i++)
            FUN_001c8d90(cape, D_004C0060[slot][n], &D_004BFD80[slot][n], 0, &pos[slot], D_004C0020[slot][n], 1,
                         1.499993f);
    }
    D_004C0000[slot][n] = id;
}
