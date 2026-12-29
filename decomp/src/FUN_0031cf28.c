#include "../include/function_names.h"
#include "../include/common.h"

/* Serviço de comandos do memory card (save e load). */

typedef __PTRDIFF_TYPE__ Arg; /* inteiro ou ponteiro de saída, conforme o comando */

typedef struct { s32 w[3]; } Name12;
typedef struct { s32 w; s16 h; } Empty;

typedef struct IconSys { /* sceMcIconSys, 0x3C4 bytes */
    char head[4];
    u16 res04;
    u16 offsLF;
    u32 res08;
    u32 transRate;
    s32 bg[4][4];
    f32 lightDir[3][4];   /* 0x50 */
    f32 lightCol[3][4];   /* 0x80 */
    f32 ambient[4];       /* 0xB0 */
    u16 title[0x22];      /* 0xC0, Shift-JIS */
    char fnView[0x40];    /* 0x104 */
    char fnCopy[0x40];    /* 0x144 */
    char fnDel[0x40];     /* 0x184 */
    char res1C4[0x200];
} IconSys;

typedef struct DirEnt { /* sceMcTblGetDir */
    u8 create[8];
    u8 res08, sec, min, hour, day, month;
    u16 year;
    s32 size;
    u8 pad14[0xC];
    char name[0x20];
} DirEnt;

typedef struct Summary {
    char name[0x2A];
    u16 year;
    u8 month, day, hour, min, sec, pad31;
} Summary;

typedef struct Card {
    s8 port, slot;
    u8 type, free, max;
    u8 pad05[7];
    u16 name[0x20];
} Card;

typedef struct Slot {
    char name[0x10];
    s8 empty;
    u8 hero0, hero1, level;
    s8 f14, f15, f16;
    u8 pad17[5];
    char data[0x14];
    s32 score;
} Slot;

typedef struct Player { u8 id; u8 pad[0xB7]; } Player;
typedef struct Cmd { s32 id, a, b; } Cmd;

extern char D_003EBBE0[], D_003EBBF8[], D_003EBC20[], D_003EBC48[], D_003EBC68[], D_003EBC80[], D_003EBC90[];
extern char D_003EBCA0[], D_003EBCB0[], D_003EBCC0[], D_003EBCD8[], D_003EBCE8[], D_003EBCF8[], D_003EBD08[];
extern char D_003EBD18[], D_003EBD28[], D_003EBD38[], D_003F9ED0[], D_003F9ED8[], D_003F9EE0[], D_003F9EF0[];
extern char D_003F9EF8[], D_00575A21[];
extern Name12 D_003EBC10;
extern Empty D_003F9EE8[];
extern s32 D_003F7604, D_003FAEB4, D_003FAEB8, D_003FAEBC, D_003FAEC4, D_003FBF78, D_003FBF80;
extern s8 D_003FBF49, D_003FBF4A, D_003FBF84, D_003FBF85, D_003FBF86, D_003FBF8C;
extern void *D_003FBF88;
extern DirEnt D_005CDB80[];
extern s32 D_005CDF80[2][2], D_005CDF90[2][2], D_005CDFA0[2][2];
extern Player D_006C2D60[];
extern Summary D_006D03C0[];
extern Card D_006D0550[];
#ifdef __mips__
extern char D_006D035C[][0x32]; /* D_006D03C0 - 2 entradas: o índice da listagem conta "." e ".." */
#define SUMMARY_NAME(i) D_006D035C[i]
#else
#define SUMMARY_NAME(i) D_006D03C0[(i) - 2].name
#endif
extern Slot D_006D05A0[];
extern char D_006D1180[][0x20];
extern IconSys D_006D1240;

extern void FUN_00148600(u16 *, const char *);
extern void FUN_00148630(char *, const u16 *);
extern void FUN_001489b0(u16 *, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void FUN_001663d0(char *);
extern void disc_read_start(void *, void *, void *, s32, s32);
extern s32 card_update(s32 *);
extern s32 card_is_busy(void);
extern void card_log(s32, void *, s32, void *);
extern void heap_free(void *);
extern void *FUN_0017b478(s32, const char *);
extern s32 FUN_0019a038(void);
extern char *FUN_0019a3d0(void);
extern s32 FUN_0019be08(void *);
extern s32 FUN_0019be18(void *);
extern void text_to_sjis(const char *, u16 *);
extern s32 FUN_001aea70(const char *);
extern s32 FUN_0031c4e0(void);
extern void FUN_0031ce50(void);
extern void card_event_push(s32, s32, s32);
extern Cmd *card_event_pop(s32);
extern s32 FUN_0031dda8(char *, s32);
extern s32 FUN_0031ddd0(void);
extern void card_slots_clear(void);
extern s32 card_check_files(void);
extern void sceMcInit(void);
extern void FUN_00350a48(const char *, ...);
extern void *lib_memset(void *, s32, s32);
extern char *lib_strcpy(char *, const char *);
extern s32 lib_sprintf(char *, const char *, ...);
extern void debug_print(s32, const char *, ...);

s32 card_service(s32 cmd, Arg arg, s32 n);

static inline Card *card(s32 i) { return &D_006D0550[i]; }
static inline s32 ne(s32 a, s32 b) { return a != b; }

s32 card_service(s32 cmd, Arg arg, s32 n) {
    char buf[16];
    union { char c[0x40]; f32 f; } text;
    s32 res;
    s32 busy;
    s32 r;
    s32 show;
    s32 st; /* novo estado, gravado em fail */
    Cmd *e;

    show = ne(cmd, 0x14) && ne(cmd, 0x17) && ne(cmd, 0x18);
    if (show)
        debug_print(0x8000, D_003EBBE0, cmd, (s32)arg, n);
    switch (cmd) {
    case 0:
        FUN_0031ce50();
        D_003FBF85 = 0;
        sceMcInit();
        lib_memset(&D_006D1240, 0, 0x3C4);
        D_006D1240.head[0] = 'P';
        D_006D1240.head[1] = 'S';
        D_006D1240.head[2] = '2';
        D_006D1240.head[3] = 'D';
        D_006D1240.offsLF = 0x1C;
        D_006D1240.lightCol[0][0] = 1.0f;
        D_006D1240.lightCol[0][1] = 0.96f;
        D_006D1240.lightCol[0][2] = 0.92f;
        D_006D1240.lightCol[0][3] = 1.0f;
        D_006D1240.lightDir[0][0] = 0.15f;
        D_006D1240.lightDir[0][1] = 0.5f;
        D_006D1240.lightDir[0][2] = -0.5f;
        D_006D1240.lightDir[0][3] = 1.0f;
        D_006D1240.ambient[0] = 0.62f;
        D_006D1240.ambient[1] = 0.63f;
        D_006D1240.ambient[2] = 0.71f;
        D_006D1240.ambient[3] = 1.0f;
        text_to_sjis(D_003EBBF8, D_006D1240.title);
        __builtin_memcpy(D_006D1240.fnView, &D_003EBC10, 12);
        __builtin_memcpy(D_006D1240.fnCopy, &D_003EBC10, 12);
        __builtin_memcpy(D_006D1240.fnDel, &D_003EBC10, 12);
        break;
    case 0x18:
        if (D_003FBF85) {
            if (!D_003FBF86) {
                D_003FBF8C = 1;
                return 0;
            }
            D_003FBF85 = 0;
        }
        busy = card_is_busy();
        D_003FBF8C = card_update(&res);
        if (!D_003FBF8C && busy) {
            e = card_event_pop(0);
            debug_print(0x8000, D_003EBC20, e->id, D_003FAEB4);
            switch (e->id) {
            case 1: {
                s32 i;
                D_003FBF4A = 0;
                for (i = 0; i < 1; i++) {
                    if (D_005CDF90[i][0]) {
                        if (D_003FBF4A == 1) {
                            st = 6;
                            goto fail;
                        }
                        D_006D0550[D_003FBF4A].slot = 0;
                        D_006D0550[D_003FBF4A].port = i;
                        D_006D0550[D_003FBF4A].type = D_005CDF80[i][0];
                        D_006D0550[D_003FBF4A].free = D_005CDFA0[0][0];
                        D_006D0550[D_003FBF4A].max = 0x63;
                        lib_sprintf(buf, D_003F9ED0, i + 'A');
                        FUN_00148600(D_006D0550[D_003FBF4A].name, buf);
                        D_003FBF4A++;
                    }
                }
                if (!D_003FBF4A) {
                    card_service(0x16, 1, 0);
                } else {
                    D_003FAEB8 = 0;
                    D_003FAEBC = 0;
                }
                break;
            }
            case 0x11:
            case 0x12:
                if (D_003FAEB4 < 0) {
                    st = 5;
                    goto fail;
                } else if (D_003FBF4A) {
                    if (cmd == 0x11) {
                        D_006D0550[0].type = 1;
                    } else {
                        D_006D0550[0].type = 0;
                        debug_print(0x8000, D_003EBC48);
                    }
                }
                break;
            case 6:
                if (D_003FAEB4 < 0) {
                    st = 9;
                    goto fail;
                }
                card_check_files();
                break;
            case 2:
                r = card_check_files();
                if (D_003FAEB4 < 0) {
                    st = 0xC;
                    if (r)
                        goto fail;
                    if (D_003FAEC4 <= 0) {
                        st = 9;
                        goto fail;
                    }
                    if (D_003FAEC4 - 2 == 9) {
                        card_service(0x16, 9, 0);
                        break;
                    }
                    goto fail;
                } else if (r || D_003FAEC4 - 2 < 9) {
                    if (D_003FAEB4 - 2 < 9)
                        debug_print(0x8000, D_003EBC68);
                    st = 0xC;
                    goto fail;
                }
                break;
            case 0xA:
                if (D_005CDF90[0][0] && D_005CDF80[0][0] && D_003FAEB4 < 0) {
                    st = 9;
                    goto fail;
                }
                card_check_files();
                break;
            case 4:
            case 0xD:
                if (D_003FAEB4 < 0) {
                    st = 7;
                    goto fail;
                }
                break;
            case 0x13:
                if (D_003FAEB4 < 0) {
                    st = 7;
                    goto fail;
                }
                if (FUN_0031dda8(FUN_0019a3d0(), FUN_0019a038()) != D_003FBF80) {
                    st = 0xD;
                    goto fail;
                }
                break;
            case 0xF:
                if (D_003FAEB4 < 0) {
                    st = 0xA;
                    goto fail;
                }
                break;
            case 0x10:
                if (D_003FAEB4 < 0) {
                    st = 1;
                    goto fail;
                } else {
                    s32 i;
                    for (i = 2; i < D_003FAEC4; i++) {
                        lib_strcpy(SUMMARY_NAME(i), D_005CDB80[i].name);
                        D_006D03C0[i - 2].year = D_005CDB80[i].year;
                        D_006D03C0[i - 2].month = D_005CDB80[i].month;
                        D_006D03C0[i - 2].day = D_005CDB80[i].day;
                        D_006D03C0[i - 2].hour = D_005CDB80[i].hour;
                        D_006D03C0[i - 2].min = D_005CDB80[i].min;
                        D_006D03C0[i - 2].sec = D_005CDB80[i].sec;
                    }
                    D_003FBF49 = D_003FAEC4 - 2;
                }
                break;
            }
        }
        break;
    case 1:
        card_service(0x16, 0, 0);
        card_log(8, 0, 0, &D_003FBF78);
        card_event_push(cmd, 0, 0);
        break;
    case 0x12:
        card_service(0x16, 0, 0);
        card_log(8, 0, 0, 0);
        card_log(0xA, 0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 0x11:
        card_service(0x16, 0, 0);
        card_log(9, 0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 0xB:
        card_service(0x16, 0, 0);
        break;
    case 0xC:
        card_service(0x16, 0, 0);
        break;
    case 3:
        D_003FBF85 = 1;
        D_003FBF88 = FUN_0017b478(0x9398, D_003F9ED8);
        disc_read_start(&D_003EBC10, D_003FBF88, &D_003FBF86, 0, 0);
        break;
    case 5:
        heap_free(D_003FBF88);
        break;
    case 4: {
        s32 i;
        card_service(0x16, 0, 0);
        card_log(0xC, D_003EBC80, 0, 0);
        card_log(0xB, D_003EBC80, 0, 0);
        card_slots_clear();
        card_log(0, D_003EBC90, 0x202, 0);
        card_log(5, D_006D05A0, 0x138, 0);
        card_log(1, 0, 0, 0);
        for (i = 0; i < 6; i++) {
            lib_sprintf(D_006D1180[i], D_003EBCA0, i);
            card_log(0, D_006D1180[i], 0x202, 0);
            card_log(5, FUN_0019a3d0(), FUN_0019a038() + 4, 0);
            card_log(1, 0, 0, 0);
        }
        card_log(0, D_003EBCB0, 0x202, 0);
        card_log(5, &D_006D1240, 0x3C4, 0);
        card_log(1, 0, 0, 0);
        card_log(0, &D_003EBC10, 0x202, 0);
        card_log(5, D_003FBF88, 0x8398, 0);
        card_log(1, 0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    }
    case 0xA:
        debug_print(0x8000, D_003EBCC0);
        card_service(0x16, 0, 0);
        card_log(8, 0, 0, &D_003FBF78);
        card_log(0xB, D_003EBC80, 0, 0);
        card_log(6, D_003F9EE0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 2:
    case 6:
        if (cmd == 2)
            debug_print(0x8000, D_003EBCD8);
        else
            debug_print(0x8000, D_003EBCE8);
        card_service(0x16, 0, 0);
        card_log(0xB, D_003EBC80, 0, 0);
        card_log(6, D_003F9EE0, 0, 0);
        card_log(0, D_003EBC90, 1, 0);
        card_log(3, D_006D05A0, 0x138, 0);
        card_log(1, 0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 0xD:
        card_service(0x16, 0, 0);
        D_003FBF80 = FUN_0031dda8(FUN_0019a3d0(), FUN_0019a038());
        lib_sprintf(D_006D1180[0], D_003EBCA0, (s32)arg);
        card_log(0, D_006D1180[0], 0x202, 0);
        card_log(5, FUN_0019a3d0(), FUN_0019a038(), 0);
        card_log(5, &D_003FBF80, 4, 0);
        card_log(1, 0, 0, 0);
        D_006D05A0[arg].empty = 0;
        D_006D05A0[arg].level = D_003F7604;
        D_006D05A0[arg].f15 = FUN_0019be08(FUN_0019a3d0());
        D_006D05A0[arg].f16 = FUN_0019be18(FUN_0019a3d0());
        D_006D05A0[arg].hero0 = D_006C2D60[0].id;
        D_006D05A0[arg].hero1 = D_006C2D60[1].id;
        D_006D05A0[arg].score = FUN_0031c4e0();
        lib_strcpy(D_006D05A0[arg].name, D_00575A21);
        FUN_001663d0(D_006D05A0[arg].data);
        card_log(0, D_003EBC90, 0x202, 0);
        card_log(5, D_006D05A0, 0x138, 0);
        card_log(1, 0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 0x13:
        card_service(0x16, 0, 0);
        lib_sprintf(D_006D1180[0], D_003EBCA0, (s32)arg);
        card_log(0, D_006D1180[0], 1, 0);
        card_log(3, FUN_0019a3d0(), FUN_0019a038(), 0);
        card_log(3, &D_003FBF80, 4, 0);
        card_log(1, 0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 0xF:
        {
            Slot *s = &D_006D05A0[arg];
            lib_memset(s, 0, 0x34);
            s->empty = 1;
            __builtin_memcpy(s, D_003F9EE8, 6);
        }
        lib_sprintf(D_006D1180[0], D_003EBCA0, (s32)arg);
        card_log(0, D_006D1180[0], 0x202, 0);
        card_log(5, FUN_0019a3d0(), FUN_0019a038() + 4, 0);
        card_log(1, 0, 0, 0);
        card_log(0, D_003EBC90, 0x202, 0);
        card_log(5, D_006D05A0, 0x138, 0);
        card_log(1, 0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 0x10:
        card_service(0x16, 0, 0);
        card_log(0xB, D_003EBC80, 0, 0);
        card_log(6, D_003F9EE0, 0, 0);
        card_event_push(cmd, 0, 0);
        break;
    case 0x15:
        *(u16 *)arg = 0;
        if (D_003FBF4A > 0)
            FUN_00148630(text.c, card(0)->name);
        if (n == -1) {
            Cmd *q = card_event_pop(1);
            if (q) {
                switch (q->id) {
                case 3:
                case 4:
                case 5:
                    n = 6;
                    break;
                case 0xD:
                    n = 1;
                    break;
                case 0xF:
                    n = 3;
                    break;
                case 0x11:
                    n = 4;
                    break;
                default:
                    n = 5;
                    break;
                }
            }
        }
        switch (n) {
        case -1:
        case 0:
            break;
        case 5:
            FUN_001489b0((u16 *)arg, FUN_001aea70(D_003F9EF0), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 1:
            FUN_001489b0((u16 *)arg, FUN_001aea70(D_003EBCF8), text.f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 2:
            FUN_001489b0((u16 *)arg, FUN_001aea70(D_003F9EF8), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 3:
            FUN_001489b0((u16 *)arg, FUN_001aea70(D_003EBD08), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 4:
            FUN_001489b0((u16 *)arg, FUN_001aea70(D_003EBD18), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 6:
            FUN_001489b0((u16 *)arg, FUN_001aea70(D_003EBD28), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            break;
        }
        break;
    case 8:
        card_service(0x16, 0, 0);
        *(s32 *)arg = 0;
        break;
    case 7: {
        s32 need;
        s32 avail;
        card_service(0x16, 0, 0);
        need = FUN_0031ddd0();
        avail = D_003FBF78;
        *(s32 *)arg = 0;
        if (avail < need) {
            FUN_00350a48(D_003EBD38, D_003FBF78, need);
            *(s32 *)arg = need - avail;
            card_service(0x16, 0xB, 0);
        }
        break;
    }
    case 9:
        return FUN_0031ddd0();
    case 0x16:
        D_003FBF84 = arg;
        break;
    case 0x17:
        return D_003FBF84;
    case 0x14:
        return D_003FBF8C;
    }
    return 1;
fail:
    card_service(0x16, st, 0);
    return 1;
}
