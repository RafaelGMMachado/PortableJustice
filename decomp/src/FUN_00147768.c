#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
#ifdef __mips__
typedef int s64 __attribute__((mode(DI))); typedef unsigned int u64 __attribute__((mode(DI)));
#else
typedef long long s64; typedef unsigned long long u64;
#endif

/* Registradores do GS e dos timers do EE. */
#define GS64(a) (*(volatile u64 *)(__PTRDIFF_TYPE__)(a))
#define EE32(a) (*(volatile u32 *)(__PTRDIFF_TYPE__)(a))
#define GS_PMODE    GS64(0x12000000)
#define GS_SMODE2   GS64(0x12000020)
#define GS_DISPFB1  GS64(0x12000070)
#define GS_DISPLAY1 GS64(0x12000080)
#define GS_DISPFB2  GS64(0x12000090)
#define GS_DISPLAY2 GS64(0x120000A0)
#define T0_COUNT EE32(0x10000000)
#define T0_MODE  EE32(0x10000010)
#define T1_MODE  EE32(0x10000810)

typedef struct { s32 count, max_count, init_count, wait_threads; u32 attr, option; } Sema;
typedef struct Img { char p0[6]; u16 h6; char p8[8]; u8 *data; } Img;

typedef struct { char p0[0x14]; s16 tbp; } Pkt;

extern s32 FUN_0031c530(void);
extern void FUN_0031c538(void);
extern void FUN_0031c4a8(s32);
extern s32 FUN_0031c2d8(s32 *);
extern s32 FUN_0031c350(void);
extern void FUN_0017b498(s32, s32, s32);
extern s32 GetThreadId(void);
extern s32 ChangeThreadPriority(s32, s32);
extern s32 CreateSema(Sema *);
extern s32 AddIntcHandler(s32, s32 (*)(s32), s32);
extern void FlushCache(s32);
extern void sceGsResetGraph(s32, s32, s32, s32);
extern s32 display_on_vblank(s32);
extern s32 FUN_0034edb8(s32);
extern void FUN_00349f98(void *, s32, s32, s32, s32, s32);
extern void FUN_0034a310(void *);
extern void FUN_00147710(void);
extern s32 lib_sprintf(char *, const char *, ...);
extern s32 lib_sscanf(const char *, const char *, ...);
extern void lib_strtod(char *, s32);
extern void FUN_00147e28(char *, s32);
extern void iop_init(void), FUN_00189ea0(void), disc_init(void), FUN_00349c20(void);
extern void FUN_0034a568(s32);
extern void dma_open_channels(void), vu_reset(void), FUN_001b3390(void);
#ifdef __mips__
extern void FUN_00144288(void);
#else /* sobra em $a0 um valor que a cadeia chamada não lê */
extern int FUN_00144288(void *);
#define FUN_00144288() FUN_00144288(0)
#endif
extern void texture_area_init(s32, s32);
extern void dma_list_init(void);
extern void FUN_00148108(s32);
extern char *lump_get(char *);
extern Img *lump_get_entry(char *, char *, s32);
extern void FUN_00147c80(u32, s32);
extern void FUN_001b3450(Img *, s32, s32, s32, u32);
extern void display_end_frame(s32, s32);
extern s32 FUN_00176b68(char *);
extern void FUN_00175a90(s32);
extern void FUN_0017b378(void), FUN_00174890(void), movie_init(void);
extern void FUN_001a2cc8(f32);
extern void FUN_0015af78(void), FUN_001080f0(void), FUN_00181be0(void), FUN_001bbdd0(void);
extern void FUN_0014b6a8(void), gs_init_context2(void);
extern void FUN_001750a8(s32);
extern void sceDmaSendN(s32, u8 *, u16);
extern void particles_init(void), FUN_00173028(void), FUN_0017d628(void);
extern void FUN_0031c410(s32);

extern char D_003CBA78[], D_003CBA88[], D_003CBA98[], D_003CBAB8[], D_003CBAC8[], D_003CBAD8[], D_003CBAE8[], D_003CBAF8[];
extern char D_003F72F0[], D_003F72F8[], D_003F7300[], D_003F7308[], D_003F7310[];
asm(".extern D_003F72B4, 4");
asm(".extern D_003F7298, 4");
extern s32 D_003F72B4;
extern s32 D_003F7298;
extern struct { u32 seed; } D_003F7278;
extern Img *D_003F7378;
extern Img *D_003FAA5C;
extern s32 D_003FAA6C, D_003FAA70, D_003FAA74, D_003FAA78, D_003FAA7C, D_003FAA80, D_003FAA84;
extern s32 D_003FAA8C, D_003FAAA4, D_003FAAA8;
extern s8 D_004D5B28[];
extern char D_004D5BB8[];

void FUN_00147768(f32 scale) {
    Sema sema;
    char buf[256];
    s32 seed;
    double d;
    s32 i;
    u32 count;
    Img *img;
    s32 top;

    GS_PMODE = 0;
    top = 0;
    D_003FAA6C = top;
    top += 0x118000;
    D_003FAA70 = top;
    top += 0x118000;
    D_003FAA7C = top;
    top += 0x8C000;
    D_003FAA80 = top;
    top += 0x8C000;
    D_003FAA74 = top;
    top += 0x10000;
    D_003FAA78 = top;
    top += 0x1000;
    D_003FAA84 = top;
    if (FUN_0031c530() == 1) {
        FUN_0031c538();
        D_003F72B4 = 0;
    }
    FUN_0031c4a8(-1);
    {
        s32 a = FUN_0031c2d8(&seed);
        s32 b = seed;
        FUN_0017b498(a, b, FUN_0031c350());
    }
    EE_COUNT(count);
    D_003F7278.seed = count;
    ChangeThreadPriority(GetThreadId(), 10);
    sema.max_count = 0x7FFFFC17;
    sema.init_count = 0;
    D_003FAAA4 = CreateSema(&sema);
    sema.max_count = 0x7FFFFC17;
    sema.init_count = 0;
    D_003FAAA8 = CreateSema(&sema);
    sceGsResetGraph(0, 1, 2, 1);
    D_003F7298 = AddIntcHandler(2, display_on_vblank, 0);
    FUN_0034edb8(2);
    GS_DISPFB2 = 0x1400;
    GS_PMODE = 0;
    FUN_00349f98(D_004D5BB8, 0, 640, 224, 0, 0);
    GS_PMODE = 0;
    FUN_0034a310(D_004D5BB8);
    GS_PMODE = 0;
    FUN_00147710();
    GS_PMODE = 0;
    FUN_00147710();
    GS_PMODE = 0;
    FUN_00147710();
    GS_SMODE2 = 1;
    GS_DISPFB1 = (s64)((D_003FAA7C >> 13) | 0x1400) | ((s64)8 << 40);
    GS_DISPFB2 = (D_003FAA7C >> 13) | 0x1400;
    GS_DISPLAY1 = 0x1BE9FF0183227C;
    GS_DISPLAY2 = 0x1BE9FF0183227C;
    lib_sprintf(buf, D_003F72F0, 1, 0.1f);
    lib_sscanf(D_003F72F8, D_003F7300, &d);
    lib_strtod(D_003F7308, 0);
    FUN_00147e28(D_003CBA98, 0x5AF);
    FlushCache(0);
    iop_init();
    FUN_00189ea0();
    disc_init();
    FUN_00349c20();
    FUN_0034a568(1);
    dma_open_channels();
    vu_reset();
    T0_MODE = 0x82;
    T0_COUNT = 0;
    T1_MODE = 0x9F;
    FUN_00144288();
    FUN_001b3390();
    texture_area_init(D_003FAA84, 0x400000 - D_003FAA84);
    dma_list_init();
    FUN_00148108(1);
    lump_get(D_003CBAB8);
    for (i = 3; i != -1; i--) {
        FUN_00147c80(0x80000000, 0);
        FUN_001b3450(lump_get_entry(D_003CBAB8, D_003CBAC8, 1), 0, 0, 5, 0x80808080);
        display_end_frame(1, 0);
    }
    FUN_00147c80(0, 0);
    display_end_frame(1, 0);
    FUN_00175a90(FUN_00176b68(D_003CBAB8));
    FUN_0017b378();
    FUN_00174890();
    movie_init();
    FUN_001a2cc8(scale);
    FUN_0015af78();
    FUN_001080f0();
    FUN_00181be0();
    FUN_001bbdd0();
    FUN_0014b6a8();
    gs_init_context2();
    lump_get(D_003CBA78);
    lump_get(D_003F7310);
    lump_get(D_003CBAD8);
    D_003F7378 = lump_get_entry(D_003CBAD8, D_003CBAE8, 1);
    FUN_001750a8(100000);
    img = lump_get_entry(D_003CBA78, D_003CBA88, 1);
#ifdef __mips__
    ((Pkt *)((__PTRDIFF_TYPE__)img->data | 0x20000000))->tbp = D_003FAA78 >> 8; /* sem passar pela cache */
#else
    ((Pkt *)img->data)->tbp = D_003FAA78 >> 8;
#endif
    EE_SYNC();
    sceDmaSendN(D_003FAA8C, img->data, img->h6);
    D_003FAA5C = lump_get_entry(D_003CBA78, D_003CBAF8, 1);
    particles_init();
    FUN_00173028();
    FUN_0017d628();
    D_004D5B28[0] = 0;
    FUN_00147710();
    FlushCache(0);
    FUN_0031c410(1);
}
