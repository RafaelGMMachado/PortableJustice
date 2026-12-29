#include "../include/function_names.h"
#include "../include/common.h"

struct Out__FUN_001a74d8 {
    s32 a;
    s32 b;
};

struct H__FUN_0025a200 {
    char p[12];
    char *w;
};

typedef struct H__FUN_0025a200 H__FUN_0025a200;

struct Q__FUN_0025a298 {
    char p[12];
    int fC;
};

struct Obj__FUN_00188fc8 {
    /* 0x00 */
    s8 unk0;
    char pad1[0x2B];

    /* 0x2C */
    char *unk2C;

    /* 0x30 */
    char pad30[0x20];

    /* 0x50 */
    s32 f50;
};

struct Ram_D_003FAD40 {
    u32 f0;
    char pad4[4];
};

struct ManagerCallback__FUN_0016a1e8 {
    u8 pad0[0x44];
    s32 (*callback)(
        void *,
        struct Out__FUN_001a74d8 *,
        struct Out__FUN_001a74d8 *,
        struct Out__FUN_001a74d8 *
    );
};

struct VEntry__FUN_0016a1e8 {
    s16 delta;
    s16 index;
    s32 (*pfn)();
};

/* Global variables */

asm(".extern D_003F78CC, 4");
asm(".extern D_003F7914, 4");
asm(".extern D_003F7918, 4");

extern char D_003CEB20[];
extern char D_003CF228[];
extern char D_003F79B8[];

extern s32 D_003FABF4;
extern struct Ram_D_003FAD40 D_003FAD40;

extern char D_003CF238[];
extern char D_003CF248[];

extern void **D_003F7540;

extern s32 D_003F78CC;
extern s32 D_003F7914;
extern s32 D_003F7918;
extern char D_003F79C0[];

extern struct Q__FUN_0025a298 *D_003FAD48;

/* External functions */

void FUN_00148630(char *, unsigned short *);
void gads_manager_create(void);

int *lump_find_entry(int, char *, int);

s64 actor_get_flags(struct Obj__FUN_00188fc8 *);

struct Out__FUN_001a74d8 *
string_key_make(struct Out__FUN_001a74d8 *, char *);

u16 *FUN_001aea70(char *);
s32 lump_get_entry(char *, char *, int);

void handle_set(H__FUN_0025a200 **, char *);

struct Obj__FUN_00188fc8 *
handle_target(struct Q__FUN_0025a298 **);

/* Declaração sem protótipo fixo: os call sites fornecidos usam dois argumentos. */
s32 lib_sprintf();

void debug_print(int, const char *, ...);

/* Callback localizado no offset 0x44 do objeto. */

typedef s32 (*FUN_0016a1e8_Callback)(
    void *,
    struct Out__FUN_001a74d8 *,
    struct Out__FUN_001a74d8 *,
    struct Out__FUN_001a74d8 *
);

void FUN_0016a1e8(void *arg0, struct Obj__FUN_00188fc8 *arg1, s32 arg2)
{
    struct Out__FUN_001a74d8 sp;
    struct Out__FUN_001a74d8 sp10;
    struct Out__FUN_001a74d8 sp20;

    char sp30[0x20];
    char sp50[0x20];
    s32 sp70;
    s32 sp74;

    s32 temp_v0;
    u16 *temp_v0_2;
    s32 temp_v0_3;
    u16 *temp_v0_4;

    void *temp_s0;
    u8 *temp_s0_2;
    void **temp_s1;

    void *temp_s0_3;
    u8 *temp_s0_4;
    void **temp_s1_2;

    struct VEntry__FUN_0016a1e8 *ent;
    struct VEntry__FUN_0016a1e8 *ent2;

    if ((arg1 != 0) &&
        (!(actor_get_flags(arg1) & (0x8000LL << 0x17)) ||
         (actor_get_flags(arg1) & (0x8000LL << 0x1D)))) {

        if ((arg2 == 0) || (D_003FABF4 == 1)) {

            if (handle_target(
                    (struct Q__FUN_0025a298 **)&D_003FAD40
                ) != arg1) {

                sp70 = 0;

                if (D_003F7540 == 0) {
                    gads_manager_create();
                }

                temp_s1 = (void **)D_003F7540;
                ent = (struct VEntry__FUN_0016a1e8 *)(*(u8 **)temp_s1 + 0x40);
                temp_s1 = (void **)((u8 *)temp_s1 + ent->delta);

                string_key_make(&sp, D_003CF228);

                string_key_make(
                    &sp10,
                    arg1->unk2C
                );

                string_key_make(
                    &sp20,
                    D_003CF238
                );

                if (ent->pfn(temp_s1, &sp, &sp10, &sp20, &sp70) != 0) {

                    lib_sprintf(
                        sp30,
                        D_003F79B8,
                        sp70,
                        D_003F79C0
                    );

                    temp_v0 = lump_get_entry(
                        sp30,
                        D_003CEB20,
                        1
                    );

                    D_003F7914 = temp_v0;

                    if (temp_v0 == 0) {
                        D_003F7914 =
                            *(s32 *)((u8 *)lump_find_entry(
                                D_003F78CC,
                                D_003CEB20,
                                1
                            ) + 4);
                    }

                    handle_set(
                        (H__FUN_0025a200 **)&D_003FAD40,
                        (char *)arg1
                    );

                    temp_v0_2 = FUN_001aea70(
                        handle_target(
                            (struct Q__FUN_0025a298 **)&D_003FAD40
                        )->unk2C
                    );

                    if (temp_v0_2 == 0) {

                        lib_sprintf(
                            (u8 *)arg0 + 4,
                            handle_target(
                                (struct Q__FUN_0025a298 **)&D_003FAD40
                            )->unk2C
                        );

                    } else {

                        FUN_00148630(
                            (char *)((u8 *)arg0 + 4),
                            temp_v0_2
                        );
                    }

                } else {

                    debug_print(
                        0x800,
                        D_003CF248,
                        arg1->unk2C
                    );
                }
            }

            *(s32 *)((u8 *)arg0 + 0x64) = 0x80;
            *(s16 *)((u8 *)arg0 + 0x0) = 0x12C;

            return;
        }

        if (arg2 == 1) {

            if (handle_target(&D_003FAD48) != arg1) {

                sp74 = 0;

                if (D_003F7540 == 0) {
                    gads_manager_create();
                }

                temp_s1_2 = (void **)D_003F7540;
                ent2 = (struct VEntry__FUN_0016a1e8 *)(*(u8 **)temp_s1_2 + 0x40);
                temp_s1_2 = (void **)((u8 *)temp_s1_2 + ent2->delta);

                string_key_make(&sp, D_003CF228);

                string_key_make(
                    &sp10,
                    arg1->unk2C
                );

                string_key_make(
                    &sp20,
                    D_003CF238
                );

                if (ent2->pfn(temp_s1_2, &sp, &sp10, &sp20, &sp74) != 0) {

                    lib_sprintf(
                        sp50,
                        D_003F79B8,
                        sp74,
                        D_003F79C0
                    );

                    temp_v0_3 = lump_get_entry(
                        sp50,
                        D_003CEB20,
                        1
                    );

                    D_003F7918 = temp_v0_3;

                    if (temp_v0_3 == 0) {
                        D_003F7918 =
                            *(s32 *)((u8 *)lump_find_entry(
                                D_003F78CC,
                                D_003CEB20,
                                1
                            ) + 4);
                    }

                    handle_set(
                        (H__FUN_0025a200 **)&D_003FAD48,
                        (char *)arg1
                    );

                    temp_v0_4 = FUN_001aea70(
                        handle_target(&D_003FAD48)->unk2C
                    );

                    if (temp_v0_4 == 0) {

                        lib_sprintf(
                            (u8 *)arg0 + 0x24,
                            handle_target(&D_003FAD48)->unk2C
                        );

                    } else {

                        FUN_00148630(
                            (char *)((u8 *)arg0 + 0x24),
                            temp_v0_4
                        );
                    }

                } else {

                    debug_print(
                        0x800,
                        D_003CF248,
                        arg1->unk2C
                    );
                }
            }

            *(s32 *)((u8 *)arg0 + 0x68) = 0x80;
            *(s16 *)((u8 *)arg0 + 0x2) = 0x12C;
        }
    }
}
