#include "../include/function_names.h"
#include "../include/common.h"

extern char D_003CFE70[];
extern char D_003CFE88[];
extern char D_003CFEA0[];
extern char D_003CFEB8[];
extern char D_003CFED8[];
extern s32 D_003F7584;
extern u8 D_003FACC4;
extern u8 D_003FACCC;
extern u8 D_003FACD4;
extern u8 D_003FACD8;
extern u8 D_003FACDC;

extern s32 text_batch_begin(s32, s32, s32, s32);
extern void text_batch_end(void);
extern void text_draw_ascii(s32, s32, char *, s32);
extern char *lib_strcat(char *, char *);
extern s32 lib_strlen(char *);

void FUN_00170e70(void)
{
    char buf[256];
    s32 y = 150;
    s32 i;

    text_batch_begin(D_003F7584, 6, 0x80787878, -1);
    i = 0;
    do {
        buf[1] = 0;
        switch (i) {
        case 0:
            buf[0] = D_003FACC4;
            lib_strcat(buf, D_003CFE70);
            break;
        case 1:
            buf[0] = D_003FACCC;
            lib_strcat(buf, D_003CFE88);
            break;
        case 2:
            buf[0] = D_003FACD4;
            lib_strcat(buf, D_003CFEA0);
            break;
        case 3:
            buf[0] = D_003FACD8;
            lib_strcat(buf, D_003CFEB8);
            break;
        case 4:
        default:
            buf[0] = D_003FACDC;
            lib_strcat(buf, D_003CFED8);
            break;
        }
        i++;
        text_draw_ascii(200, y, buf, lib_strlen(buf));
        y += 20;
    } while (i < 5);
    text_batch_end();
}
