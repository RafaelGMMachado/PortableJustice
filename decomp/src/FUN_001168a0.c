/* Prepara a tela de carregamento (dica, pacote, capa animada) e dispara a thread dela. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F6F38, 1");
asm(".extern D_003F6F39, 1");
asm(".extern D_003F6ED4, 4");
asm(".extern D_003F6F34, 4");
asm(".extern D_003F6F00, 4");
asm(".extern D_003F6F08, 4");
asm(".extern D_003F6F30, 4");
asm(".extern D_003F6F3C, 4");
asm(".extern D_003F6F40, 4");
asm(".extern D_003F6F44, 4");
asm(".extern D_003F6F48, 4");
asm(".extern D_003F6F4C, 4");
asm(".extern D_003F6F50, 4");

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[12]; } Mat34;
typedef struct Tex { char p0[6]; u16 n; char p8[8]; char *data; } Tex;
typedef struct Vif { char p0[0x4A]; s8 n; char p4B[0x68 - 0x4B]; char *part[1]; } Vif;
typedef struct Cape { char p0[0x3D0]; char *vt; char p3D4[0xC]; } Cape;
typedef struct Thread { s32 status; void (*entry)(void *); char *stack; s32 size; void *gp; s32 prio; } Thread;

extern s32 D_003F6F00, D_003F6F08, D_003F6F30, D_003F6F48, D_003F6F4C, D_003F6F50;
extern u32 D_003F6F34, D_003F7278;
extern volatile s32 D_003F6F3C;
extern s32 D_003F6F44;
extern volatile s8 D_003F6F39;
extern s32 D_003F6ED4;
extern s8 D_003F6F38;
extern s8 D_003F798C;
extern Cape *D_003F6F40;
extern Tex *volatile D_003FA988;
extern Tex *volatile D_003FA98C;
extern Vif *volatile D_003FA984;
extern char D_003C9FA0[], D_003C9FB0[], D_003C9FC0[], D_003C9FD0[], D_003C9FF0[], D_003CA000[], D_003CA010[];
extern char D_003CA020[], D_003CA030[], D_003CA040[], D_003C9EE8[], D_003F6F58[], D_00575A21[], D_003B1B00[];
extern s64 D_003C9FE0[];
extern u16 D_003A5210[], D_003A5310[];
extern Thread D_004C21C0;
extern char D_004C01C0[];

extern void FUN_00116370(void *);
extern s32 lib_sprintf(char *, const char *, ...);
extern u16 *FUN_001aea70(char *);
extern void FUN_001485d0(u16 *, u16 *);
extern u32 lib_strlen(const char *);
extern void *FUN_00176d48(char *);
extern void *lump_get(char *);
extern void *lump_get_entry(char *, char *, s32);
extern void *heap_alloc(s32, char *, s32);
extern void lib_memcpy(void *, const void *, s32);
extern void FUN_00175a90(void *);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat34 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void *FUN_0017c778(s32);
extern Cape *ClothBase_construct(Cape *, Vif *, Tex *, const Mat34 *, const V3 *, const V3 *, const V3 *, const V3 *,
                          s32, s32, const V3 *, f32, f32, f32, f32);
extern s32 CreateThread(Thread *);
extern void FUN_0034f220(s32, s32);
extern void debug_print(s32, const char *, ...);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline Cape *cape_new(Cape *c, Vif *vif, Tex *tex, const Mat34 *m, const V3 *a, const V3 *b, const V3 *d,
                             const V3 *e, const V3 *v)
{
    ClothBase_construct(c, vif, tex, m, a, b, d, e, 16, 16, v, 6.2f, 6.0f, -30.0f, 0.96f);
    return c;
}

static inline void mzero(Mat34 *m)
{
    lib_memset(m, 0, sizeof(Mat34));
}

static inline void *get_gp(void)
{
    void *gp;

#ifdef __mips__
    asm volatile("add %0,$0,$28" : "=r"(gp));
#else
    gp = 0; /* só o console guarda o ponteiro global de cada thread */
#endif
    return gp;
}

void FUN_001168a0(void)
{
    char name[32];
    union { char text[16]; V3 v; } u;
    Mat34 m;
    V3 p1, p2, p3, v;
    void *pack;
    char *texName;
    char *vifName;
    void *scrn;
    u16 *text;

    if (D_003F6F38)
        return;
    texName = D_003C9FA0;
    D_003F6F38 = 1;
    D_003F798C = 0;
    D_003F6F00 = 0;
    D_003F6F08 = 0;
    D_003F6F30 = 0;
    pack = 0;
    D_003F6F34 = rnd();
    D_003F6F39 = 0;
    vifName = D_003C9FB0;
    if (D_003F6ED4 == 0) {
        s32 n, tip, last;

        n = rnd() % 20 + D_003F6F50;
        n = n % 20;
        tip = n + 1;
        last = D_003F6F48;
        D_003F6F50++;
        if (tip == last) {
            tip = n + 2;
            if (tip == 21)
                tip = 1;
        }
        D_003F6F48 = tip;
        lib_sprintf(u.text, D_003C9FC0, tip);
        text = FUN_001aea70(u.text);
        FUN_001485d0(D_003A5210, text);
        lib_sprintf(name, D_003C9FD0, D_00575A21);
        if (lib_strlen(name) < 13)
            pack = FUN_00176d48(name);
        if (pack == 0) {
            s32 k = rnd() & 7;

            if (k == D_003F6F4C)
                k = rnd() & 7;
            if (D_003F6F4C == -1)
                k = 0;
            D_003F6F4C = k;
            if (k == 0)
                __builtin_memcpy((s64 *)name, D_003C9FE0, 12);
            else
                lib_sprintf(name, D_003C9FF0, k);
            pack = lump_get(name);
        }
        text = FUN_001aea70(D_003C9EE8);
        FUN_001485d0(D_003A5310, text);
        scrn = lump_get(D_003CA000);
        if (D_003F6ED4 == 0) {
            Tex *tex = lump_get_entry(name, texName, 1);
            Vif *vif = lump_get_entry(name, vifName, 1);
            Tex *frame = lump_get_entry(D_003CA000, D_003CA010, 1);
            Cape *cape;
            Mat34 *mp;
            s32 size = tex->data - (char *)tex + tex->n * 16;

            D_003FA988 = heap_alloc(size, D_003CA020, 1);
            lib_memcpy(D_003FA988, tex, size);
            D_003FA988->data = (char *)((D_003FA988->data - (char *)tex) + (__PTRDIFF_TYPE__)D_003FA988);
            size = frame->data - (char *)frame + frame->n * 16;
            D_003FA98C = heap_alloc(size, D_003CA030, 1);
            lib_memcpy(D_003FA98C, frame, size);
            D_003FA98C->data = (char *)((D_003FA98C->data - (char *)frame) + (__PTRDIFF_TYPE__)D_003FA98C);
            {
                s32 size = vif->part[vif->n] - (char *)vif;

                D_003FA984 = heap_alloc(size, D_003CA040, 1);
                lib_memcpy(D_003FA984, vif, size);
            }
            {
                char **p = D_003FA984->part;
                s32 delta = (char *)D_003FA984 - (char *)vif;
                s32 i;

                for (i = 0; i <= D_003FA984->n; i++)
                    p[i] += delta;
            }
            FUN_00175a90(pack);
            FUN_00175a90(scrn);
            mzero(&m);
            mp = &m;
            FUN_00140fb0(mp);
            FUN_00141bf0(mp, 0, -0x8000);
            v3_set(&u.v, -45.0f, 0.0f, 0.0f);
            v3_set(&p1, 0.0f, 0.0f, 9.0f);
            v3_set(&p2, 0.0f, 0.0f, 9.0f);
            v3_set(&p3, 45.0f, 0.0f, 0.0f);
            cape = FUN_0017c778(sizeof(Cape));
            v3_set(&v, 0.0f, 0.0f, 0.0f);
            cape_new(cape, D_003FA984, D_003FA988, mp, &u.v, &p1, &p2, &p3, &v);
            D_003F6F40 = cape;
            cape->vt = D_003B1B00;
        }
    }
    if (D_003F6F44 == -1) {
        D_004C21C0.entry = FUN_00116370;
        D_004C21C0.stack = D_004C01C0;
        D_004C21C0.size = 0x2000;
        D_004C21C0.gp = get_gp();
        D_004C21C0.prio = 1;
        D_003F6F44 = CreateThread(&D_004C21C0);
    }
    D_003F6F3C = 0;
    FUN_0034f220(D_003F6F44, 0);
    debug_print(2, D_003F6F58);
}
