struct Hero { char p0[0x784]; int state; };
struct PlayerSlot { int character; char p4[0x68]; struct Hero *hero; char p70[0x14]; float f84; char p88[0x30]; };
extern struct PlayerSlot D_006C2D60[];
extern char D_003F7D52;
extern float D_003FABC0;

float FUN_001c5390(int idx)
{
    float v = 0.867971f;
    float mx;
    if (D_003F7D52 != 0)
        v = 0.75f;
    if (idx != -1)
        v *= D_006C2D60[idx].f84;
    mx = 3.572001f;
    v *= D_003FABC0;
    if (D_006C2D60[idx].hero->state == 3)
        v = 0.0f;
    if (v > mx)
        v = mx;
    return v;
}
