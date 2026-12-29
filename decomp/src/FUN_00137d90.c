/* FUN_00137d90: atualiza o redemoinho: segura o dono no chao, roda 60 particulas e aplica dano a cada 15 quadros.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec;
typedef struct 
{
  f32 r;
  f32 z;
  u16 angle;
} Particle;
typedef struct 
{
  s16 delta;
  s16 index;
  void *(*fn)();
} VEntry;
typedef struct 
{
  VEntry *vt;
} Obj;
typedef struct 
{
  char data[0x30];
} Xf;
typedef struct 
{
  s32 id;
} Ref;
typedef struct 
{
  s32 active;
  s32 handle;
} Trail;
typedef struct Self
{
  s32 pad0;
  Ref owner;
  VEntry *vt;
  u32 flags;
  s32 emitter[3];
  Particle p[60];
  Trail trail;
  Xf xf;
  Ref target;
  s32 end;
  s32 pad32C;
  f32 damage;
} Self;
extern Obj *handle_target(Ref *);
extern s32 actor_get_flags(Obj *);
extern s32 FUN_0018af88(s32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018adc8(s32, Xf *);
extern void FUN_0018ad88(s32);
extern void FUN_001acd30(Obj *, Obj *, s8 *);
extern f32 FUN_00142c98(u16);
extern f32 FUN_00142d50(s32);
extern void particle_add(s32, Vec *, Vec *, f32);
extern void FUN_00143180(Xf *, Vec *, Vec *, f32);
extern void FUN_00163408(f32, f32, Obj *, Obj *, s32, s32, s32, s32, Vec *);
extern s32 D_003F736C;
extern s32 D_003F75AC;
extern s8 D_003F7238[];
extern struct { u32 seed; } D_003F7278;
extern Vec D_004D5838;
inline static void set(Vec *v, f32 x, f32 y, f32 z)
{
  v->x = x;
  v->y = y;
  v->z = z;
}

inline static void orient(Xf *xf, Vec *a, Vec *u)
{
  Vec at = *a;
  Vec up = *u;
  FUN_00143180(xf, &at, &up, 1.0f);
}
inline static s32 valid(Ref *h) { return h->id != 0; }
inline static f32 frand(void)
{
  D_003F7278.seed = (D_003F7278.seed * 0x19660D) + 0x3C6EF35F;
  return ((s32) (D_003F7278.seed >> 16)) * (1.0f / 65536.0f);
}

s32 EffectWhirlpool_v2(Self *self)
{
  Vec pos;
  Vec v;
  s32 i, j;
  Trail *trail;
  if (!(((self->flags & 1) && (!(actor_get_flags(handle_target(&self->owner)) & 0x800000))) && ((D_003F75AC == 0) || (valid(&self->target) && (!(actor_get_flags(handle_target(&self->target)) & 0x800000))))))
  {
    goto die;
  }
  if (D_003F736C >= self->end)
  {
    Obj *t = handle_target(&self->target);
    FUN_001acd30(handle_target(&self->owner), t, D_003F7238);
    die:
    if (self != 0)
    {
      VEntry *e = &self->vt[21];
      e->fn(((char *) self) + e->delta, 3);
    }

    return 0;
  }
  {
    Obj *o = handle_target(&self->owner);
    VEntry *e = &o->vt[1];
    pos = *((Vec *) e->fn(((char *) o) + e->delta));
  }
  {
    Obj *o = handle_target(&self->owner);
    VEntry *e = &o->vt[35];
    Obj *m = (Obj *) e->fn(((char *) o) + e->delta);
    VEntry *f = &m->vt[11];
    if (!(((s32 (*)(void *)) f->fn)(((char *) m) + f->delta) & 8))
    {
      Obj *a = handle_target(&self->owner);
      VEntry *s = &a->vt[4];
      char *th = ((char *) a) + s->delta;
      Obj *b = handle_target(&self->owner);
      VEntry *g = &b->vt[3];
      ((void (*)(void *, s16)) s->fn)(th, ((s32 (*)(void *)) g->fn)(((char *) b) + g->delta) - 3000);
    }
  }
  set(&v, 0.0f, 1.0f, 0.0f);
  orient(&self->xf, &pos, &v);
  {
    trail = &self->trail;
    if (!FUN_0018af88(trail->handle))
    {
      trail->handle = FUN_0018ac88();
      self->trail.active = 1;
    }
    FUN_0018ad50(trail->handle);
    FUN_0018adc8(trail->handle, &self->xf);
  }
  set(&v, 0.0f, 0.0f, 0.0f);
  for (i = 0; i < 60; i++)
  {
    Particle *q = self->p;
    f32 *r = &q[i].r;
    v.z = self->p[i].z;
    *r += frand() + (-0.5f);
    v.x = FUN_00142c98(self->p[i].angle) * (*r);
    v.y = (-FUN_00142d50(self->p[i].angle)) * (*r);
    particle_add(self->emitter[0], &v, &D_004D5838, 0.0f);
    particle_add(self->emitter[1], &v, &D_004D5838, 0.0f);
    self->p[i].angle += 2500;
    v.z = 12.0f;
    particle_add(self->emitter[2], &v, &D_004D5838, 0.0f);
  }

  FUN_0018ad88(trail->handle);
  for (j = 0; j < 60; j++)
  {
    Vec at;
    Particle *q = self->p;
    f32 *r = &q[j].r;
    v.z = self->p[j].z;
    *r += frand() + (-0.5f);
    v.x = FUN_00142c98(self->p[j].angle) * (*r);
    v.y = (-FUN_00142d50(self->p[j].angle)) * (*r);
    at.x = v.x * 0.5f;
    at.y = v.y * 0.5f;
    at.z = frand() * (-40.0f);
    v.x += pos.x;
    v.y += pos.y;
    v.z += pos.z;
    particle_add(self->emitter[2], &v, &at, 0.0f);
  }

  {
    s32 period = 15;
    if ((D_003F736C % period) == 0)
    {
      s32 kind = (actor_get_flags(handle_target(&self->owner)) & 0x1000) ? (0x80) : (0x04000080);
      Obj *a = handle_target(&self->owner);
      Obj *t = handle_target(&self->target);
      f32 d = self->damage * period;
      FUN_00163408(d, d, a, t, kind, 0, 0, 0, &D_004D5838);
    }
  }
  return 1;
}
