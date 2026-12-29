typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Ent {
    char pad0[4];
    char f4;
    char pad5[0x33];
    u16 f38;
    char pad3a[0x12];
    s32 f4c;
};
struct Node { s32 f0; s32 f4; };
extern struct Ent D_00696A10[];
extern char D_003F8018[];
extern struct Node *FUN_00175d30(s32, char *, s32);
extern void FUN_001a4038(s32);

void FUN_001a5c18(s32 arg0) {
    s32 i;
    s32 j;
    struct Node *n;

    i = 0;
    while ((n = FUN_00175d30(arg0, D_003F8018, i)) != 0) {
        j = 0;
        do {
            if ((D_00696A10 + j)->f4 && (D_00696A10 + j)->f4c == n->f4)
                FUN_001a4038(j | ((D_00696A10 + j)->f38 << 8) | 0x8000);
            j++;
        } while (j < 0x20);
        i++;
    }
}
