/* FUN_00100f80: comando de script: cada jogador perto de um objeto com o nome dado leva dano e e empurrado
   para longe dele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *(*f)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Player { char pad0[0x6C]; Obj *obj; char pad70[0xB8 - 0x70]; } Player;
typedef struct Args { s32 f0; s32 name; s32 radius; s32 damage; s32 push; } Args;
typedef struct Str { char buf[0x110]; } Str;
typedef struct Handle { void *p; } Handle;
typedef struct Damage {
    Handle target;
    Handle source;
    f32 amount;
    s32 fC;
    s32 f10, f14, f18, f1C, f20;
    s32 f24;
} __attribute__((aligned(16))) Damage;

extern Player D_006C2D60[];
extern s32 D_003FABE0[2];
extern s32 D_003FABCC;
extern void FUN_0019d198(Str *, void *, s32);
extern char *FUN_0019d240(Str *);
extern void FUN_00184030(char *, Obj **, s32);
extern void handle_set(Handle *, void *);
extern void FUN_00380f70(Damage *, s32);
extern f32 sqrtf(f32);

static inline void *vcall(Obj *o, s32 n) { return o->vt[n].f((char *)o + o->vt[n].d); }
static inline void handle_init(Handle *h, void *o) { h->p = 0; handle_set(h, o); }
static inline f32 dist2(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline f32 v3_len(V3 *a) { return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z); }
static inline void v3_scale(V3 *r, f32 k) { v3_set(r, r->x * k, r->y * k, r->z * k); }
static inline void v3_norm(V3 *r) { v3_scale(r, 1.0f / v3_len(r)); }
static inline void damage_init(Damage *d, void *target, void *source)
{
    handle_init(&d->target, target);
    handle_init(&d->source, source);
    d->amount = 0.0f;
    d->f10 = 0; d->f14 = 0; d->f18 = 0; d->f1C = 0; d->f20 = 0;
    d->f24 = 1;
}

s32 script_hitPlayers(void *vm, Args *args)
{
    Str name;
    Obj *list[100];
    s32 i, j;

    FUN_0019d198(&name, vm, args->name);
    FUN_00184030(FUN_0019d240(&name), list, 100);
    for (i = 0; list[i]; i++) {
        Obj *o = list[i];
        for (j = 0; j < D_003FABCC; j++) {
            V3 a = *(V3 *)vcall(D_006C2D60[D_003FABE0[j]].obj, 1);
            V3 b = *(V3 *)vcall(o, 1);
            if (dist2(&a, &b) < (f32)(args->radius * args->radius)) {
                Damage dmg;
                V3 v;
                damage_init(&dmg, D_006C2D60[D_003FABE0[j]].obj, 0);
                dmg.amount = (f32)args->damage;
                { Obj *p = D_006C2D60[D_003FABE0[j]].obj; p->vt[30].f((char *)p + p->vt[30].d, &dmg); }
                v3_set(&v, a.x - b.x, a.y - b.y, 0.0f);
                v3_norm(&v);
                v3_scale(&v, (f32)args->push);
                { Obj *m = vcall(D_006C2D60[D_003FABE0[j]].obj, 35); m->vt[6].f((char *)m + m->vt[6].d, D_006C2D60[D_003FABE0[j]].obj, &v); }
                FUN_00380f70(&dmg, 2);
            }
        }
    }
    return 0;
}
