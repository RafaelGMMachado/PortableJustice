typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Item { char pad[220]; };
struct Obj4;
struct Node { struct Item *items; struct Obj4 *o4; s32 f8; s32 fC; };

void FUN_001938a0(struct Item *);
void FUN_001961a0(struct Obj4 *);

void FUN_001951a8(struct Node *arg0) {
    s32 i = 0;
    FUN_001961a0(arg0->o4);
    do {
        FUN_001938a0(arg0->items + i);
        i++;
    } while (i < 15);
    arg0->f8 = 0;
    arg0->fC = 0;
}
