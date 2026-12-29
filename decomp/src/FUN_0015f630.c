typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V2 { f32 x, y; } V2;
extern V2 D_003CE7E8[];
extern f32 D_003CE800[];
extern V2 D_003CE830[];
extern s32 D_003FABA8;
extern f32 D_003FAC78;
extern f32 D_003FAC7C;
extern f32 D_003FAC80;
extern f32 D_003FAC84;
extern f32 D_003FAC88;
void FUN_00177748(void);

void FUN_0015f630(void) {
    FUN_00177748();
    D_003FAC7C = D_003CE7E8[D_003FABA8].x;
    D_003FAC80 = D_003CE7E8[D_003FABA8].y;
    D_003FAC78 = D_003CE800[D_003FABA8];
    D_003FAC84 = D_003CE830[D_003FABA8].x;
    D_003FAC88 = D_003CE830[D_003FABA8].y;
}
