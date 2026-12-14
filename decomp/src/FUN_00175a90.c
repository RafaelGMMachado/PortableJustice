/* FUN_00175a90: tira da tabela de recursos carregados a entrada cujo bloco é `data`, liberando-o
   (hipótese). */
typedef int s32;

typedef struct {
    char name[0x10];
    char *data;  /* 0x10 */
    s32 flags;   /* 0x14 */
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;     /* 0x24 */
} Entry;

asm(".extern D_003F7B28, 4");

extern s32 D_003F7B28;
extern Entry D_005ADA50[];
extern char D_003D0330[];
extern void FUN_00350a48(const char *, ...);
extern void FUN_00175880(char *, char *, s32);
extern void FUN_00175a20(char *);
extern void FUN_00175058(char *);

void FUN_00175a90(char *data)
{
    s32 i;
    s32 k;

    for (i = 0; i < D_003F7B28; i++) {
        if (D_005ADA50[i].data == data) break;
    }

    if (i != D_003F7B28) {
        FUN_00350a48(D_003D0330, &D_005ADA50[i]);
        if (D_005ADA50[i].flags & 1) {
            FUN_00175880(data, data + 0x100, 0);
        } else {
            FUN_00175a20(data);
        }
        if (D_005ADA50[i].f24 != 0) {
            FUN_00175058(data);
        }
        for (k = i; k < D_003F7B28 - 1; k++) {
            D_005ADA50[k] = (D_005ADA50 + 1)[k];
        }
        D_003F7B28--;
    }
}
