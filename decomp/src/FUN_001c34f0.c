/* FUN_001c34f0: acha o objeto usável mais próximo do jogador, liga ou desliga o marcador, monta o texto da ação
 * (cortado com "..." quando não cabe) e, se o botão foi apertado, usa o objeto. Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj Obj;
typedef struct VE { s16 d; s16 pad; void *f; } VE;
struct Obj { VE *vt; };
typedef struct Slot {
    char _00[0xC];
    f32 life;           /* 0x0C */
    char _10[0x5C];
    Obj *obj;           /* 0x6C */
    char _70[0x48];
} Slot;
typedef struct Marker { char _00[0x52C]; s32 id; } Marker;
typedef struct Pad { char _00[0xC]; s32 held; s32 pressed; } Pad;
typedef struct Self {
    char _000[0x368];
    s32 player;         /* 0x368 */
    char _36C[0x24];
    Marker *marker;     /* 0x390 */
    s32 markerId;       /* 0x394 */
    char _398[4];
    s32 textFrame;      /* 0x39C */
    char _3A0[0x2E4];
    char probeA[0x38];  /* 0x684 */
    char probeB[4];     /* 0x6BC */
} Self;

asm(".extern D_003F85FC, 4");
extern Slot D_006C2D60[];
extern u16 D_006C2950[][256];
extern s32 D_003FACF8[2];
extern char D_003F8820[];
extern void *D_003F7AE0;
extern s32 D_003F7584;
extern s32 D_003F736C;
extern struct { s32 v; } D_003F85FC;

extern void FUN_00182890(V3 *, V3 *, Obj **, s32);
extern s64 actor_get_flags(void *);
extern void *FUN_001da180(void *);
extern void *FUN_001dc660(void *);
extern s32 FUN_001ccca8(s32);
extern Marker *FUN_00171380(void *, s32);
extern Marker *FUN_0016df08(char *, s32);
extern void FUN_0016b9f0(Marker *, s32);
extern void FUN_0016ba78(Marker *, f32);
extern void FUN_0016e968(Marker *, s32);
extern void FUN_0016ba80(Marker *, s32);
extern void *PhProp_type(void);
extern s32 lib_type_info_equal(void *, void *);
extern s32 FUN_00164d40(s32);
extern void FUN_001486b0(u16 *, u16 *);
extern void FUN_001485d0(u16 *, u16 *);
extern s32 FUN_0014df28(s32, u16 *, s32);
extern s32 FUN_00148758(u16 *);
extern void FUN_001c3328(Self *, u16 *);

typedef V3 *(*PFV)(void *);
typedef s32 (*PFT)(void *, u16 *, s32);
typedef void (*PFU)(void *, s32);
typedef void *(*PFI)(void);

#define VENT(o, off) ((VE *)((char *)(o)->vt + (off)))
static inline V3 *getpos(Obj *o)
{
    return ((PFV)VENT(o, 8)->f)((char *)o + VENT(o, 8)->d);
}
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

void FUN_001c34f0(Self *self, Pad *pad, s32 draw)
{
    V3 p, lo, hi;
    Obj *list[256];
    V3 q;
    u16 text[200];
    s32 best, i;
    f32 bestDist;

    if (D_006C2D60[self->player].life <= 0.0f)
        return;
    if (!D_006C2D60[self->player].obj)
        return;
    best = -1;
    bestDist = 10000000.0f;
    {
        V3 *px = getpos(D_006C2D60[self->player].obj);
        V3 *py = getpos(D_006C2D60[self->player].obj);
        V3 *pz = getpos(D_006C2D60[self->player].obj);
        v3_set(&p, px->x, py->y, pz->z);
    }
    v3_set(&lo, p.x - 48.0f, p.y - 48.0f, p.z - 60.0f);
    v3_set(&hi, p.x + 48.0f, p.y + 48.0f, p.z + 60.0f);
    FUN_00182890(&lo, &hi, list, 256);
    for (i = 0; list[i]; i++) {
        Obj *o = list[i];
        if (actor_get_flags(o) & 0x8000000) {
            f32 dx, dy, dz, d;
            q = *getpos(o);
            dx = q.x - p.x;
            dy = q.y - p.y;
            dz = q.z - p.z;
            d = dx * dx + dy * dy + dz * dz;
            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }

    if ((FUN_001da180(self->probeA) || FUN_001dc660(self->probeB)) && !FUN_001ccca8(self->player)) {
        if (!self->marker) {
            self->marker = FUN_00171380(D_003F7AE0, self->markerId);
            if (!self->marker) {
                self->marker = FUN_0016df08(D_003F8820, self->player == 1 ? 6 : 5);
                FUN_0016b9f0(self->marker, 15);
                FUN_0016ba78(self->marker, -1.0f);
                FUN_0016e968(self->marker, D_003FACF8[self->player]);
                self->markerId = self->marker->id;
            } else
                FUN_0016ba80(self->marker, 1);
        }
    } else if (self->marker) {
        Marker *m = FUN_00171380(D_003F7AE0, self->markerId);
        if (m) {
            FUN_0016ba78(m, 0.0f);
            FUN_0016ba80(m, 0);
        }
        self->marker = 0;
    }

    if (best != -1 && !FUN_001ccca8(self->player)) {
        Obj *o = list[best];
        s32 kind;

        text[0] = 0;
        kind = ((PFT)VENT(o, 0x100)->f)((char *)o + VENT(o, 0x100)->d, text, self->player);
        if (text[0]) {
            if (text[0] != ' ' || text[1]) {
                if (kind) {
                    s32 code;
                    void *ti = ((PFI)((void **)o->vt)[1])();
                    lib_type_info_equal(ti, PhProp_type());
                    if (kind == 1)
                        code = FUN_00164d40(D_003FACF8[self->player]);
                    else
                        code = FUN_00164d40(0x10);
                    D_006C2950[self->player][0] = code;
                    D_006C2950[self->player][1] = 0;
                    FUN_001486b0(D_006C2950[self->player], text);
                } else
                    FUN_001485d0(D_006C2950[self->player], text);
                if (FUN_0014df28(D_003F7584, D_006C2950[self->player], 1000000) >= 0x227) {
                    s32 n;
                    while (FUN_0014df28(D_003F7584, D_006C2950[self->player], 1000000) >= 0x227 &&
                           (n = FUN_00148758(D_006C2950[self->player])) > 0)
                        D_006C2950[self->player][FUN_00148758(D_006C2950[self->player]) - 1] = 0;
                    n = FUN_00148758(D_006C2950[self->player]);
                    D_006C2950[self->player][n - 4] = '.';
                    D_006C2950[self->player][n - 3] = '.';
                    D_006C2950[self->player][n - 2] = '.';
                    D_006C2950[self->player][n - 1] = 0;
                }
                if (draw) {
                    if (self->textFrame != D_003F736C - 1)
                        FUN_001c3328(self, D_006C2950[self->player]);
                    self->textFrame = D_003F736C;
                }
            }
            if (!draw) {
                if (((kind == 1 && (pad->pressed & D_003FACF8[self->player])) ||
                     (kind == 2 && (pad->pressed & 0x10))) && !(pad->held & 4)) {
                    D_003F85FC.v = self->player;
                    ((PFU)VENT(o, 0x108)->f)((char *)o + VENT(o, 0x108)->d, self->player);
                }
            }
        }
    }
    if (draw && self->textFrame >= 0 && self->textFrame != D_003F736C) {
        FUN_001c3328(self, 0);
        self->textFrame = -10;
    }
}
