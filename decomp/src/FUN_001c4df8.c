typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { char p0[6]; s8 lv; s8 lv2; char pad[0xB0]; } Entry;
extern Entry D_006C2D60[];
typedef struct { s8 b[5]; } T5;
extern T5 D_003F8838;

typedef struct Obj {
    char pad[0x368];
    s32 type;
    char pad2[0x60];
    s32 f3cc;
} Obj;

void FUN_001c4df8(Obj *o) {
    if (o->f3cc != 0) {
        Entry *e = &D_006C2D60[o->type];
        s32 v = e->lv;
        if (v > 0) {
            if (v == 0x13) {
                e->lv = 0;
                e->lv2 = 0;
                o->f3cc = 0;
            } else {
                T5 t = D_003F8838;
                s32 i;
                for (i = 1; i < 5; i++) {
                    if (e->lv == t.b[i]) {
                        e->lv = t.b[i - 1];
                        break;
                    }
                }
            }
        }
    }
}
