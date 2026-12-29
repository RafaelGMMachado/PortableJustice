typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct Obj { char pad[0x72C]; char *t[19]; } Obj;

void FUN_001cd5e8(Obj *o)
{
  o->t[0] = (char *) o + 0x4D4;
  o->t[1] = (char *) o + 0x4E8;
  o->t[2] = (char *) o + 0x548;
  o->t[3] = (char *) o + 0x558;
  o->t[4] = (char *) o + 0x568;
  o->t[5] = (char *) o + 0x598;
  o->t[6] = (char *) o + 0x5AC;
  o->t[7] = (char *) o + 0x5DC;
  o->t[8] = (char *) o + 0x5F8;
  o->t[9] = (char *) o + 0x610;
  o->t[10] = (char *) o + 0x620;
  o->t[11] = (char *) o + 0x640;
  o->t[12] = (char *) o + 0x658;
  o->t[15] = (char *) o + 0x670;
  o->t[16] = (char *) o + 0x6E8;
  o->t[13] = (char *) o + 0x684;
  o->t[14] = (char *) o + 0x6BC;
  o->t[17] = (char *) o + 0x6F8;
  o->t[18] = (char *) o + 0x71C;
}
