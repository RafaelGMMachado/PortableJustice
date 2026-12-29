/* Desenha uma marca colorida em cada osso do modelo do personagem (depuracao). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef void *(*PFP)(void *);
typedef V3 *(*PFV)(void *);

extern V3 D_004D5838[];
extern s32 D_003F736C;
extern s32 D_003FAA5C;
extern void FUN_0017e2c0(void *, V3 *, void *, void *, u32, f32, V3 *, V3 *);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s16, s32);

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline V3 *vpos(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFV)e->f)((char *)o + e->d); }
static inline void v3zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }
static inline s32 v3ne(const V3 *a, const V3 *b)
{
    s32 r = 0;

    if (a->x != b->x || a->y != b->y || a->z != b->z)
        r = 1;
    return r;
}

void func_001F55C0(void *self)
{
    V3 pos;
    V3 last;
    s32 i;

    v3zero(&pos);
    v3zero(&last);
    pos = D_004D5838[0];
    for (i = 0; i < 63; i++) {
        void *model, *pose, *rot;
        V3 at;

        last = pos;
        model = vget(vget(self, 0x138), 0x10);
        at = *vpos(self, 8);
        rot = vget(self, 0x18);
        pose = vget(vget(vget(self, 0x120), 0x40), 0x58);
        FUN_0017e2c0(model, &at, rot, pose, i, 1.0f, &pos, 0);
        if (v3ne(&pos, &last)) {
            u32 color;

            switch (i) {
            case 0: color = 0xFFFFFFFF; break;
            case 1: color = 0xFF0000FF; break;
            case 2: color = 0xFF00FF00; break;
            case 3: color = 0xFFFF0000; break;
            case 4: color = 0xFF00FFFF; break;
            case 5: color = 0xFFFF00FF; break;
            case 6: color = 0xFFFFFF00; break;
            default: color = 0xFF969696; break;
            }
            face_sprite_add(&pos, 100.0f, 2000.0f, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, color >> 24,
                         D_003FAA5C, D_003F736C % 255, 7);
        }
    }
}
