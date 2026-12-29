#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F75F8, 4");
asm(".extern D_003F7604, 4");
asm(".extern D_003F75D8, 4");
asm(".extern D_003F75E8, 4");
asm(".extern D_003F75F0, 4");
asm(".extern D_003F75EC, 4");
asm(".extern D_003F75DC, 2");
asm(".extern D_003F75AC, 4");

typedef struct Key1a74d8 {
    s32 w[4];
} Key1a74d8;

typedef struct Frame {
    Key1a74d8 k[6];
    char rest[0x40];
} Frame;

#define sp10 ((char *) &fr)

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Obj3f7540 {
    VEnt *vtable;
} Obj3f7540;

typedef struct Ent2C {      /* D_003A5520, 0x2C bytes */
    char *name;
    s8 b4;
    s8 b5;
    char pad6[2];
    f32 f8;
    f32 fC;
    f32 f10;
    char pad14[4];
    f32 f18;
    char pad1C[0xC];
    u16 h28;
} Ent2C;

typedef struct Ent50 {
    char name[0x50];
} Ent50;

typedef struct Lvl {
    s32 count;
    char pad4[0x20];
    char *items;            /* 0x24, 0x3C bytes cada */
} Lvl;

typedef struct Cfg { char pad[0x1C]; s32 f1C; } Cfg;

typedef struct Player { char pad[0x88]; s8 b88; char pad89[0x2F]; } Player;

typedef struct Pos { s32 x, y, z; } Pos;

extern s32 D_003F75F8;
extern s32 D_003FAC3C;
extern s32 D_003FAC40;
extern s32 D_003FAC44;
extern char D_003CDDC8[];
extern char D_003CDF58[];
extern char D_003F7620[];
extern char D_003CDF68[];
extern char D_00575A2A[];
extern char D_003F7638[];
extern char D_003F7640[];
extern s32 D_003F78C4;
extern Cfg *D_003F7AE0;
extern char D_003CDF78[];
extern char D_003F7648[];
extern s16 D_003FAD52;
extern char D_003F7650[];
extern char D_003CDFB0[];
extern Ent2C D_003A5520[];
extern char D_003F7658[];
extern char D_003F7660[];
extern char D_003F7668[];
extern char D_003F7670[];
extern char D_003F7678[];
extern char D_003F7680[];
extern char D_003F7688[];
extern char D_003CDFC8[];
extern s32 D_003F7278;
extern s32 D_003F727C;
extern char D_003F7690[];
extern char D_003F7698[];
extern char D_003CDFD8[];
extern s32 D_003F7604;
extern f32 D_003F75D8;
extern char D_003CDFE8[];
extern char D_003F76A0[];
extern char D_003F76A8[];
extern Obj3f7540 *D_003F7540;
extern char D_003CDFF8[];
extern char D_003CE008[];
extern Lvl *D_003F7368;
extern f32 D_003F8530;
extern char D_003CE018[];
extern s32 D_003FAC74;
extern char D_003CE028[];
extern char D_003F76B0[];
extern f32 D_003F75E8;
extern f32 D_003F75F0;
extern f32 D_003F75EC;
extern u16 D_003F75DC;
extern s16 D_003FAC56;
extern s16 D_003FAC54;
extern s32 D_003FAC60;
extern char D_00575140[];
extern char D_003CDC78[];
extern char D_003CE038[];
extern s32 D_003F75AC;
extern char D_003CE078[];
extern s32 D_003FAC34;
extern char D_003F76B8[];
extern s32 D_003F6EC4;
extern char D_003CE0B8[];
extern char D_003CE0F0[];
extern char D_00575A21[];
extern char D_003F76C0[];
extern char D_003CE130[];
extern char D_003CE140[];
extern char D_003CE150[];
extern char D_003CE160[];
extern char D_003F76C8[];
extern char D_003CE170[];
extern char D_003CE180[];
extern char D_003F76D0[];
extern char D_003F76D8[];
extern char D_003CE190[];
extern char D_003CE1A0[];
extern s32 D_003FABF0;
extern char D_003CE1B0[];
extern char D_003CE1F0[];
extern char D_003F76E0[];
extern char D_003F76E8[];
extern char D_003F76F0[];
extern char D_003F76F8[];
extern char D_003F7700[];
extern char D_003F7708[];
extern char D_003F7710[];
extern char D_003CE240[];
extern char D_003F7718[];
extern s32 D_003FAA60;
typedef struct B24 { s32 w[6]; } B24;
extern B24 D_004D5B18;
extern char D_003F7720[];
extern char D_003F7728[];
extern s32 D_003F85F8;
extern Player D_006C2D60[];
extern s8 D_003FAC6B;
extern char D_003CE250[];
extern char D_003CE290[];

extern void debug_print(s32, const char *, ...);
extern void FUN_0017b438(char *, s32);
extern void FUN_00147e28(char *, s32);
extern s32 FUN_0019b818(char *);
extern void FUN_0019d2b0(void);
extern s32 lib_strcasecmp(char *, char *);
extern void FUN_00160488(void);
extern void FUN_00175148(s32);
extern void heap_shutdown_all(void);
extern s32 FUN_0017b4e0(void);
extern s32 FUN_0017b418(void);
extern s32 FUN_001651b0(s32);
extern void FUN_00350a48(const char *, ...);
extern void FUN_001168a0(void);
extern void FUN_00148cc0(s32);
extern void FUN_00148cc8(void);
extern void lib_strcpy(char *, char *);
extern s32 lib_strcmp(char *, char *);
extern s32 lib_strncmp(char *, char *, s32);
extern s32 lib_strlen(char *);
extern s32 lib_strstr(char *, char *);
extern void lib_sprintf(char *, char *, char *);
extern void FUN_001770e0(char *);
typedef struct Res { s32 u0; void *p4; s32 u8; } Res;
extern void *lump_get(char *);
extern Res *FUN_00175d30(void *, char *, s32);
extern Res *lump_find_entry(void *, char *, s32);
extern void FUN_001a7130(s32);
extern void FUN_001a7128(s32);
extern char *FUN_001a3508(void);
extern void FUN_001a12b0(char *, s32);
extern void FUN_001a15f8(s32);
extern void lib_memcpy(char *, void *, s32);
extern void FUN_001a4ee0(char *);
extern s32 FUN_0014fd40(void);
extern s32 FUN_00110318(void);
extern void gads_manager_create(void);
extern Key1a74d8 *string_key_make(Key1a74d8 *, const char *);
extern void FUN_001b8928(s32);
extern void FUN_001b4b48(Lvl *);
extern s32 FUN_00176b68(char *);
extern void FUN_001b9188(void *);
extern void FUN_0017ea30(f32);
extern void FUN_0015f630(s32);
extern void FUN_00144250(char *);
extern void FUN_001441b8(char *, char *);
extern s32 FUN_00148358(char *);
extern s32 FUN_0019a250(void);
extern void FUN_0019a310(void);
extern s32 FUN_00148e00(char *);
extern void character_select_start(void);
extern void FUN_001c2cd8(void);
extern void FUN_00160988(void);
extern void FUN_00162e38(void);
extern void FUN_00320d58(void);
extern void FUN_001ccd58(s32);
extern signed char player_pad_index(s32);
extern void FUN_001cccc8(s32);
extern void FUN_0019a340(void);
extern void FUN_00179b70(char *, char *);
extern void FUN_00174948(char *, s32);
extern void FUN_001b4ee8(Lvl *);
extern void FUN_001668a0(void);
extern void FUN_001a2690(void);
extern void FUN_0019d6d8(void);
extern void FUN_00172ac0(Pos *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void FUN_00179cd0(char *);
extern void FUN_00169b40(void);
extern void FUN_002a15f0(void);
extern void FUN_001ad668(void);
extern void FUN_0019b888(char *);
extern void FUN_0017c690(s32, s32);
extern void FUN_00176a40(void);

typedef s32 (*VFn)(void *, Key1a74d8 *, Key1a74d8 *, Key1a74d8 *);

static inline void kinit(Key1a74d8 *k, const char *t) {
    string_key_make(k, t);
}

static inline Obj3f7540 *get_instance(void) {
    if (D_003F7540 == 0) {
        gads_manager_create();
    }
    return D_003F7540;
}

void FUN_00160d58(char *arg0) {
    Frame fr;
    s32 i;
    s32 found;
    s32 one;
    s32 k;
    s32 m;
    char buf[0x1400];
    Res *r;
    void *vp;

    one = 1;
    D_003F75F8 = one;
    D_003FAC3C = 0;
    D_003FAC40 = 0;
    D_003FAC44 = 0;
    debug_print(2, D_003CDF58);
    FUN_0017b438(D_003CDDC8, 0x72B);
    debug_print(2, D_003F7620);
    FUN_00147e28(D_003CDDC8, 0x72D);
    debug_print(2, D_003CDF68, D_00575A2A, arg0);
    if (FUN_0019b818(arg0) != 0) {
        FUN_0019d2b0();
    }
    if ((lib_strcasecmp(arg0, D_003F7638) == 0 || lib_strcasecmp(arg0, D_003F7640) == 0) && D_003F78C4 == 0) {
        D_003F7AE0->f1C = 0;
    } else {
        D_003F7AE0->f1C = one;
    }
    i = 0;
    FUN_00160488();
    FUN_00175148(9);
    heap_shutdown_all();
    FUN_00350a48(D_003CDF78, arg0, FUN_0017b4e0(), FUN_0017b418(), FUN_001651b0(1));
    FUN_00350a48(D_003F7648);
    FUN_00147e28(D_003CDDC8, 0x79E);
    D_003FAD52 = 0;
    FUN_001168a0();
    FUN_00148cc0(0xFF0000);
    FUN_00350a48(D_003F7650);
    debug_print(2, D_003CDFB0);
    debug_print(2, D_003F7620);
    lib_strcpy(sp10, arg0);
    for (; D_003A5520[i].name != 0 && lib_strcmp(sp10, D_003A5520[i].name) != 0; i++) {
    }
    if (D_003A5520[i].name == 0) {
        lib_strcpy(sp10, arg0);
        for (i = 0; D_003A5520[i].name != 0 && lib_strncmp(sp10, D_003A5520[i].name, lib_strlen(sp10)) != 0; i++) {
        }
    }
    if (D_003A5520[i].name == 0) {
        lib_strcpy(sp10, arg0);
        for (i = 0; D_003A5520[i].name != 0 && lib_strstr(sp10, D_003A5520[i].name) == 0; i++) {
        }
    }
    FUN_00350a48(D_003F7658);
    FUN_00147e28(D_003CDDC8, 0x7F4);
    found = 0;
    lib_sprintf(sp10, D_003F7660, arg0);
    FUN_00350a48(D_003F7668);
    FUN_001770e0(sp10);
    FUN_00350a48(D_003F7670);
    FUN_00147e28(D_003CDDC8, 0x7FD);
    FUN_00148cc8();
    FUN_00148cc0(0xFFAAAA);
    FUN_00350a48(D_003F7678);
    lib_sprintf(sp10, D_003F7680, arg0);
    D_003F7368 = FUN_00175d30(lump_get(sp10), D_003F7688, 0)->p4;
    debug_print(2, D_003CDFC8);
    D_003F7278 = D_003F727C;
    FUN_001a7130(0x3C);
    FUN_001a7128(0x3C);
    {
        char *p = FUN_001a3508();
        if (p != 0) {
            s32 j;

            for (j = 0; p[j * 0x50] != 0 && lib_strstr(p + j * 0x50, D_003F7690) == 0; j++) {
            }
            if (p[j * 0x50] != 0) {
                FUN_001a12b0(p + j * 0x50, 2);
                found = 1;
            }
        }
    }
    if (found == 0) {
        FUN_001a15f8(2);
    }
    FUN_00350a48(D_003F7698);
    lib_sprintf(sp10, D_003F7680, arg0);
    vp = lump_get(sp10);
    if (vp != 0 && lump_find_entry(vp, D_003CDFD8, 1) != 0) {
        r = lump_find_entry(vp, D_003CDFD8, 1);
        lib_memcpy(buf, r->p4, r->u8);
        buf[r->u8] = 0;
        FUN_001a4ee0(buf);
    } else {
        FUN_001a4ee0(0);
    }
    FUN_00147e28(D_003CDDC8, 0x844);
    D_003F75D8 = (f32) D_003A5520[i].b4 + 2.0f;
    if (D_003F7604 == 2) {
        D_003F75D8 = (f32) (D_003A5520[i].b4 + 2) * 0.75f + 34.0f;
    } else if (D_003F7604 == 3) {
        D_003F75D8 = (f32) (D_003A5520[i].b4 + 2) * 0.75f + 61.0f;
    } else if (D_003F7604 == 4) {
        D_003F75D8 = (f32) (D_003A5520[i].b4 + 2) * 0.75f + 88.0f;
    } else if (D_003F7604 == 5) {
        D_003F75D8 = (f32) (D_003A5520[i].b4 + 2) * 0.75f + 115.0f;
    }
    if (lib_strcmp(arg0, D_003CDFE8) == 0) {
        D_003F75D8 = 1.0f;
    } else if (lib_strcmp(arg0, D_003F76A0) == 0) {
        D_003F75D8 = 2.0f;
    }
    FUN_00350a48(D_003F76A8);
    if (FUN_0014fd40() == 0 && FUN_00110318() == 0) {
        s32 res = 0x1E;
        Key1a74d8 *kb;
        Key1a74d8 *kc;
        Obj3f7540 *o = get_instance();
        VEnt *e = &o->vtable[15];
        void *obj = (char *) o + e->delta;

        string_key_make((Key1a74d8 *) (sp10 + 0), D_003CDFF8);
        string_key_make(kb = (Key1a74d8 *) (sp10 + 16), arg0);
        string_key_make(kc = (Key1a74d8 *) (sp10 + 32), D_003CE008);
        if (((VFn) e->fn)(obj, (Key1a74d8 *) sp10, kb, kc) != 0) {
            Obj3f7540 *o2 = get_instance();
            VEnt *e2 = &o2->vtable[11];
            void *obj2 = (char *) o2 + e2->delta;

            kinit(&fr.k[3], D_003CDFF8);
            kinit(&fr.k[4], arg0);
            kinit(&fr.k[5], D_003CE008);
            res = ((VFn) e2->fn)(obj2, &fr.k[3], &fr.k[4], &fr.k[5]);
        }
        if (res != 0) {
            FUN_001b8928(res);
        }
    }
    FUN_001b4b48(D_003F7368);
    D_003F8530 = D_003A5520[i].f18;
    D_003FAC74 = FUN_00176b68(D_003CE018);
    FUN_001b9188(FUN_00175d30(lump_get(D_003CE028), D_003F76B0, 0)->p4);
    FUN_0017ea30((f32) D_003A5520[i].b5);
    D_003F75E8 = D_003A5520[i].f8;
    D_003F75F0 = D_003A5520[i].f10;
    D_003F75EC = D_003A5520[i].fC;
    D_003F75DC = D_003A5520[i].h28;
    D_003FAC56 = 0;
    D_003FAC54 = 0;
    D_003FAC60 = 0;
    if (FUN_0014fd40() == 0 && FUN_00110318() == 0) {
        FUN_0015f630(0);
    }
    FUN_00147e28(D_003CDDC8, 0x89F);
    FUN_00144250(D_00575140);
    for (k = 0; k < D_003F7368->count; k++) {
        FUN_001441b8(D_00575140, D_003F7368->items + k * 0x3C + 8);
    }
    if (FUN_00148358(D_003CDC78) != 0 || FUN_0019a250() != 0) {
        debug_print(2, D_003CE038);
        FUN_0019a310();
    }
    D_003F75AC = FUN_00148e00(arg0);
    FUN_00350a48(D_003CE078, arg0, FUN_0017b4e0(), FUN_0017b418(), FUN_001651b0(1));
    D_003FAC34 = 0;
    if (FUN_0014fd40() == 0 && lib_strcmp(arg0, D_003F76B8) != 0) {
        if (D_003F6EC4 != 0) {
            character_select_start();
        } else if (FUN_00110318() == 0) {
            FUN_001c2cd8();
            FUN_00160988();
            D_003FAC34 = 1;
        } else {
            debug_print(2, D_003CE0B8);
        }
    }
    FUN_00162e38();
    FUN_00350a48(D_003CE0F0, arg0, FUN_0017b4e0(), FUN_0017b418(), FUN_001651b0(1));
    if (lib_strcasecmp(D_00575A21, D_003F76C0) == 0) {
        lump_get(D_003CE130);
        lump_get(D_003CE140);
        lump_get(D_003CE150);
        lump_get(D_003CE160);
    }
    if (lib_strcasecmp(D_00575A21, D_003F76C8) == 0) {
        lump_get(D_003CE170);
    }
    if (lib_strcmp(D_00575A21, D_003F76B8) == 0) {
        lump_get(D_003CE180);
    }
    if (lib_strcmp(D_00575A21, D_003F76D0) == 0 || lib_strcmp(D_00575A21, D_003F76D8) == 0) {
        lump_get(D_003CE190);
        lump_get(D_003CE1A0);
    }
    if (FUN_00110318() == 0) {
        FUN_00320d58();
        FUN_001ccd58(0);
        FUN_001ccd58(1);
        if (D_003FABF0 == 1) {
            FUN_001cccc8(player_pad_index(1));
        }
        if (FUN_00148358(D_003CDC78) != 0 || FUN_0019a250() != 0) {
            debug_print(2, D_003CE1B0);
            FUN_0019a340();
        } else {
            debug_print(2, D_003CE1F0);
            FUN_00179b70(arg0, D_00575A21);
        }
    }
    FUN_00350a48(D_003F76E0);
    FUN_00174948(D_003CDDC8, 0x8F1);
    FUN_00350a48(D_003F76E8);
    FUN_00350a48(D_003F76F0);
    FUN_00350a48(D_003F76F8);
    FUN_001b4ee8(D_003F7368);
    FUN_00350a48(D_003F7700);
    FUN_001668a0();
    FUN_00350a48(D_003F7708);
    FUN_001a2690();
    FUN_001a2690();
    FUN_00350a48(D_003F7710);
    FUN_0019d6d8();
    debug_print(2, D_003CE240);
    debug_print(2, D_003F7620);
    FUN_00147e28(D_003CDDC8, 0x90D);
    D_003F75F8 = 0;
    FUN_00350a48(D_003F7718);
    {
        s32 *q = (s32 *) &D_004D5B18;
        Pos *v = (Pos *) sp10;
        s32 fl = 0x80;
        s32 w0, p1, p2;
        if (D_003FAA60 & 0x20000000) {
            fl = 0x20;
        }
        if (D_003FAA60 & 0x4000000) {
            fl = 0x40;
        }
        w0 = q[-6];
        q -= 6;
        p2 = q[2]; p1 = q[1];
        *v = *(Pos *) &D_004D5B18;
        {
            register s32 a3 asm("$5") = q[3];
            register s32 a5 asm("$7") = q[5];
            FUN_00172ac0(v, a3, q[4], a5, 0, w0, p1, p2, 0, fl);
        }
    }
    FUN_00174948(D_003CDDC8, 0x91D);
    FUN_00147e28(D_003CDDC8, 0x91E);
    FUN_00179cd0(arg0);
    FUN_00350a48(D_003F7720);
    FUN_00169b40();
    FUN_00148cc8();
    FUN_00350a48(D_003F7728);
    for (m = 0; m < D_003F85F8; m++) {
        (D_006C2D60 + m)->b88 = 0x1E;
    }
    if (FUN_00148358(D_003CDC78) != 0) {
        D_003FAC6B = 0;
    } else if (FUN_0019a250() != 0) {
        D_003FAC6B = 0;
    } else if (FUN_0014fd40() != 0) {
        D_003FAC6B = 0;
    } else if (D_003FAC34 == 0) {
        D_003FAC6B = 0;
    } else if (FUN_00110318() != 0) {
        D_003FAC6B = 0;
    } else {
        D_003FAC6B = 0x1E;
    }
    FUN_002a15f0();
    FUN_001ad668();
    FUN_0019b888(arg0);
    FUN_0017c690(0, 0);
    FUN_00176a40();
    FUN_00350a48(D_003CE250, arg0, FUN_0017b4e0(), FUN_0017b418(), FUN_001651b0(1));
    debug_print(0x20, D_003CE290, FUN_001651b0(0));
}
