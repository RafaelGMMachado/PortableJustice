#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s32 pad[3]; s32 unkC; s32 unk10; } Pad;
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 pad[2]; short delta; short idx; V3 *(*fn)(void *); } VEntry;
typedef struct { char *vtbl; } Obj;
typedef struct { char pad[0x6C]; Obj *obj; s32 f70; char pad74[0x44]; } Hero;

asm(".extern D_003F75B8, 4");
asm(".extern D_003F7588, 4");
asm(".extern D_003F75AC, 4");

extern Hero D_006C2D60[];
extern char D_003CDBE0[], D_003CDBF8[], D_003CDC18[], D_003CDC28[], D_003CDC38[], D_003CDC60[], D_003CDC78[];
extern char D_004C0120[];
extern s8 D_00575258[], D_00575268[];
extern s8 D_003F798C, D_003F7D52, D_003F7E90, D_003FAC6A, D_003FAC6B;
extern s32 D_003F6DF8, D_003F6ECC, D_003F6ED0, D_003F72B4, D_003F736C, D_003F7588;
extern s32 D_003F75AC, D_003F75B8, D_003F786C, D_003F85F4, D_003F85F8, D_003FA174;
extern s32 D_003FA198, D_003FA20C, D_003FABC8, D_003FABF0, D_003FAC48, D_003FAC4C, D_003FAD58;

extern void FUN_00110da8(char *);
extern void FUN_00110e08(char *);
extern s32 FUN_00111750(char *);
extern s32 FUN_00111780(char *);
extern void FUN_001113a8(char *);
extern void FUN_00119268(s8 *, s32, s8 *, s32);
extern s32 FUN_00148358(char *);
extern void hero_swap_update(void);
extern void text_batch_begin(s32, s32, s32, s32);
extern void FUN_0014d788(s32, s32, s32);
extern void text_batch_end(void);
extern void text_draw_centered(s32, s32, char *, s32);
extern s32 FUN_0015ebf8(void);
extern s32 FUN_001651b0(s32);
extern s32 FUN_0017b4e0(void);
extern s32 player_is_present(s32);
extern s64 actor_get_flags(Obj *);
extern Pad *pad_input(s32);
extern void FUN_00189f80(s32, s32);
extern void save_checkpoint(s32);
extern s32 FUN_0019a390(void);
extern s32 FUN_0019c1a0(s32);
extern s32 FUN_0019c4d0(void);
extern s32 FUN_0019c588(void);
extern s32 FUN_001a2eb8(void);
extern s32 FUN_001a5fb0(void);
extern s32 two_hero_scene_update(void);
extern s32 FUN_001ccca8(s32);
extern void FUN_001ccd58(s32);
extern signed char player_pad_index(s32);
extern Pad *player_pad_input(s32);
extern s32 FUN_0031c358(void);
extern s32 FUN_0031c3e8(void);
extern void FUN_003300f0(s32, s32);
extern void FUN_003301d8(s32);
extern s32 lib_sprintf(char *, const char *, ...);

static inline s32 roundi(f32 v) { return (s32)(v >= 0.0f ? v + 0.5f : v - 0.5f); }

void task_gameMiscSync(void) {
    s32 i;
    s32 j;

    if (D_003F75B8 > 0) {
        D_003F75B8--;
    }
    if (D_003FAC4C != 0) {
        if (D_003F798C == 0 && D_003FA198 == 0 && D_003FA20C == 0) {
            for (i = 0; i < D_003F85F8; i++) {
                if (player_is_present(i) && (pad_input(i)->unk10 & 0x800) && i == D_003FA174 && D_003F7D52 == 0) {
                    FUN_003301d8(-1);
                    D_003F786C = 0;
                    D_003F7E90 = 0;
                    D_003FAC4C = 0;
                }
            }
        }
        FUN_001113a8(D_004C0120);
        if (FUN_0019a390() != 0 && D_003F6DF8 == 0) {
            char buf[0x100];
            V3 pos;
            Obj *obj;
            VEntry *e;
            s32 a;

            if (D_003FABC8 < 0 || D_003FABC8 >= D_003F85F8) {
                return;
            }
            obj = D_006C2D60[D_003FABC8].obj;
            if (obj == 0) {
                return;
            }
            e = (VEntry *)obj->vtbl;
            pos = *e->fn((char *)obj + e->delta);
            if (pad_input(1)->unkC & 2) {
                return;
            }
            text_batch_begin(D_003F7588, 7, 0x80404040, -1);
            lib_sprintf(buf, D_003CDBE0, FUN_001651b0(0));
            FUN_0014d788(0x80404040, -1, 0);
            text_draw_centered(FUN_0019c1a0(0x140), FUN_0019c4d0(), buf, 0x2710);
            lib_sprintf(buf, D_003CDBF8, roundi(pos.x), roundi(pos.y), D_003CDC18, D_003CDC28);
            text_draw_centered(FUN_0019c1a0(0x140), FUN_0019c4d0() + 0xF, buf, 0x2710);
            lib_sprintf(buf, D_003CDC38, FUN_0031c3e8() / 1024, FUN_0031c358() / 1024, FUN_0017b4e0() / 1024);
            text_draw_centered(FUN_0019c1a0(0x140), FUN_0019c588() - 0xF, buf, 0x2710);
            a = FUN_001a2eb8();
            if (a < 0) {
                FUN_0014d788(0x80000080, -1, 0);
            }
            lib_sprintf(buf, D_003CDC60, a >> 10);
            text_draw_centered(FUN_0019c1a0(0x140), FUN_0019c588(), buf, 0x2710);
            text_batch_end();
        }
    } else if (D_003FAC48 != 0) {
        if (two_hero_scene_update() == 0) {
            D_003F786C = 0;
            D_003F7E90 = 0;
            D_003FAC48 = 0;
        }
    } else if (D_003F75B8 == 0) {
        if (FUN_0015ebf8() == 0 && D_003F6ED0 == 0 && FUN_00148358(D_003CDC78) == 0 && D_003FAD58 == 0) {
            for (i = 1; i < 2; i++) {
                if (player_is_present(i) && (pad_input(i)->unk10 & 0x800) && D_003F72B4 == 0 &&
                    D_003F7D52 == 0 && D_003FABF0 == 1) {
                    FUN_00189f80(1, i);
                    break;
                }
            }
            for (j = 0; j < D_003F85F8; j++) {
                if (player_is_present(j)) {
                    if ((player_pad_input(j)->unk10 & 0x800) && D_003F72B4 == 0) {
                        if (D_003F7D52 == 0) {
                            if (D_003FABF0 == 1 && FUN_001ccca8(j)) {
                                D_003FABF0 = 2;
                                FUN_001ccd58(0);
                                FUN_001ccd58(1);
                            } else {
                                D_003F786C = 1;
                                D_003F7E90 = 1;
                                FUN_003300f0(player_pad_index(j), 0);
                                D_003FAC4C = 1;
                            }
                        }
                    } else if (player_pad_input(j)->unk10 & 0x100) {
                        if (D_006C2D60[j].obj != 0 && D_003FABF0 > 0 && D_006C2D60[j].f70 == 0 &&
                            !(actor_get_flags(D_006C2D60[j].obj) & 0x800000)) {
                            if (D_003F7D52 == 0) {
                                D_003F786C = 1;
                                D_003F7E90 = 1;
                                D_003FAC4C = 0;
                            }
                            if (FUN_001a5fb0() != 0) {
                                D_003FAC48 = 1;
                            } else {
                                D_003F786C = 0;
                                D_003F7E90 = 0;
                            }
                        }
                    }
                }
            }
        }
    }

    if (D_00575258[0] != 0 && D_003F6ECC == 0 && D_003F736C > 0) {
        s8 *q = D_00575268[0] != 0 ? D_00575268 : 0;
        FUN_00119268(D_00575258, 1, q, 0x800);
        D_00575258[0] = 0;
    }
    if (D_003FAC6B > 0) {
        if (--D_003FAC6B == 0) {
            save_checkpoint(1);
            D_003FAC6A = 0;
        }
    }
    if (D_003F75AC != 0) {
        hero_swap_update();
    }
    if (D_003F85F4 != 0) {
        if (FUN_00111750(D_004C0120) == 0 || FUN_00111780(D_004C0120) == 0) {
            D_003F85F4 = 0;
            FUN_00110da8(D_004C0120);
            FUN_00110e08(D_004C0120);
        }
    }
}
