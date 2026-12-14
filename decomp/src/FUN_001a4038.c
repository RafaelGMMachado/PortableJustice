typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct V3 { f32 x, y, z; };
struct Obj;
struct Ent {
    u32 x0;
    s8 alive;
    u8 p5;
    u16 x6;
    struct Obj *obj;
    u8 pC[0x1C];
    u8 pl[4];
    struct V3 pos;
    u16 idx;
    u8 x3A;
    s8 x3B;
    u8 x3C;
    u8 p3D[3];
    f32 f40;
    f32 f44;
    f32 f48;
    struct Obj *owner;
};
struct Link {
    u32 x0;
    u16 flags;
    s16 slot;
    s16 id;
    u8 pA[10];
};
struct Bit {
    s8 word;
    s8 bit;
};
extern struct Ent D_00696A10[];
extern struct Link D_006979D8[];
extern struct Bit D_003A5C68[];
/* Bitsets de 2 palavras como objetos (classe com u32[2] no C++ original): como struct, e nao
   como vetor solto, o codigo sai na ordem do jogo. */
struct BS { u32 v[2]; };
extern struct BS D_003FB088;
extern struct BS D_003FB090;

void FUN_001a4038(s32 h)
{
    s32 slot, id, i;

    if (h == -1)
        return;
    if (h & 0x8000) {
        id = (h >> 8) & 0x7F;
        slot = h & 0xFF;
        if (D_00696A10[slot].idx == id)
            D_00696A10[slot].alive = 0;
        for (i = 0; i < 43; i++) {
            if ((D_006979D8[i].flags & 4) && D_006979D8[i].slot == slot && D_006979D8[i].id == id)
                FUN_001a4038(i);
        }
        return;
    }
    D_003FB090.v[D_003A5C68[h].word] |= 1 << D_003A5C68[h].bit;
    D_003FB088.v[D_003A5C68[h].word] &= ~(1 << D_003A5C68[h].bit);
    D_006979D8[h].flags = 0;
}
