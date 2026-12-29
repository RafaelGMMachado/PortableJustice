#include "../include/function_names.h"
asm(".extern D_003F7F78, 4");
#include "../include/common.h"
struct U64 { u64 v; } __attribute__((packed));
struct H8 { u64 v; } __attribute__((packed));
struct V12 { struct H8 h; u32 t; };
struct Fn { u8 p0[8]; s16 off; u8 pA[2]; void *(*cb)(void *); };
struct Arg { struct Fn *fn; };
struct Obj { u8 p0[0x3C]; u8 type; };
struct Ent {
  u32 x0; s8 alive; u8 p5; u16 x6; struct Obj *obj; u8 pC[0x1C];
  u8 pl[4];
  u8 v[12];
  u16 idx; u8 x3A; s8 x3B; u8 x3C; u8 p3D[3];
  f32 f40, f44, f48; void *owner;
};
extern struct Ent D_00696A10[];
extern s8 D_006978A0[];
extern char D_003D3670[];
extern char D_003D36C8[];
extern u16 D_003F7F78;
s8 game_is_paused(void);
struct Ent *FUN_001068b8(struct Ent *, struct Obj *, s32, f32, f32, f32, f32, f32);
void list_free_all(void *);
void FUN_00174bc8(void *, void *, void *);
void debug_print(s32, char *, ...);
s32 FUN_001a43f8(struct Obj *obj, struct Arg *arg, f32 f)
{
  struct Ent *e;
  s32 free_i;
  register s32 lim asm("$7");
  register s32 c asm("$2");
  s32 n;
  s32 i;
  register s32 t asm("$6");
  u16 k;
  if (obj == 0) return -1;
  free_i = -1; n = 0;
  t = obj->type;
  if (t >= 102) t = 0;
  for (i = 0; i < 32; i++) {
    if (D_00696A10[i].alive == 0) { free_i = i; }
    else if (D_00696A10[i].obj->type == t) {
      n++;
      if (t != 0 && (lim = D_006978A0[t], c = n < lim, !c)) { debug_print(8, D_003D3670); return -1; }
    }
  }
  if (free_i == -1) { debug_print(8, D_003D36C8, 32); return -1; }
  e = &D_00696A10[free_i];
  e->x6 = 0;
  FUN_001068b8(e, obj, 4, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
  if (arg) {
    list_free_all(D_00696A10[free_i].pl);
    FUN_00174bc8(D_00696A10[free_i].pl, (u8 *)arg + 0x20, arg);
    *(struct V12 *)D_00696A10[free_i].v = *(struct V12 *)arg->fn->cb((u8 *)arg + arg->fn->off);
    e->x3A = 0;
  } else {
    e->x3A = 1;
  }
  D_00696A10[free_i].x3B = game_is_paused();
  D_00696A10[free_i].x3C = 0;
  D_00696A10[free_i].f40 = f;
  D_00696A10[free_i].f44 = 360.0f;
  D_00696A10[free_i].f48 = 840.0f;
  k = D_003F7F78;
  D_00696A10[free_i].idx = k;
  D_00696A10[free_i].owner = obj;
  D_003F7F78 = (k + 1) & 0x7F;
  return free_i | (D_00696A10[free_i].idx << 8) | 0x8000;
}
