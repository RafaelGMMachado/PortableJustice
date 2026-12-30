/* FUN_00234f80: atualiza o objeto (animacao, raycast a frente e giro ate o alvo). Irma da FUN_00236b00, sem o som. */
#include "../include/function_names.h"
#include "../include/target_mask.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef int s64 __attribute__((mode(DI))); typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;

struct Obj;

/* objeto consultado pelo slot 36 */
struct Ctl;
typedef struct CtlVt {
    char p00[0x30];
    s16 d30; s16 i30;
    s32 (*f34)(void *);
} CtlVt;
typedef struct Ctl { CtlVt *vt; } Ctl;

typedef struct ObjVt {
    char p00[8];
    s16 d08; s16 i08;
    V3 *(*f0C)(void *);
    char p10[8];
    s16 d18; s16 i18;
    s32 (*f1C)(void *);
    s16 d20; s16 i20;
    void (*f24)(void *, s16);
    char p28[0x120 - 0x28];
    s16 d120; s16 i120;
    Ctl *(*f124)(void *);
} ObjVt;

typedef struct Obj {
    ObjVt *vt;
    char p004[0xA8 - 4];
    char pool[4];
    s8 fAC;
    char p0AD[0x260 - 0xAD];
    void **mgr;
} Obj;

typedef struct Alvo {
    char p00[0xC];
    Obj *obj;
} Alvo;

/* handle preenchido pelo raycast; 12 bytes para ficar em sp+0, antes dos vetores */
typedef struct Hit { Alvo *p; s32 pad[2]; } Hit;

typedef struct Self {
    char p00[0x10];
    Obj *obj;
    char p14[0x30 - 0x14];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    char p44[0x54 - 0x44];
    f32 f54;
    char p58[0x180 - 0x58];
    void *f180;
    s32 f184;
} Self;

asm(".extern D_003F8E8C, 4");
asm(".extern D_003F8E98, 4");
asm(".extern D_003F8EA0, 4");
asm(".extern D_003F8EA4, 4");
asm(".extern D_003F8F28, 4");

extern s32 D_003F736C;
extern char *D_003F8E8C;
extern char *D_003F8E98;
extern char *D_003F8EA0;
extern char *D_003F8EA4;
extern char *D_003F8F28;

extern s32 FUN_001f4ba0(Obj *, char *, char *, s32, s32, void **, f32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_00137280(Obj *, s32, s32, f32);
extern s32 FUN_001a43f8(void *, Obj *, f32);
extern void FUN_001a36b8(s32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3 *, s32, f32, f32, s64, Hit *, s32, f32, s32);
#else
extern void FUN_00322300(V3 *, s32, TargetMask, Hit *, s32, s32, f32, f32, f32);
#endif
extern void FUN_001f8018(void *, s32, V3 *, V3 *);
extern s16 FUN_00142d70(f32, f32);
extern s16 FUN_001440e0(s32, s32, f32, f32, f32);
extern void list_free_all(void *);
extern f32 sqrtf(f32);

static inline V3 *obj_pos(Obj *o)
{
    return o->vt->f0C((char *)o + o->vt->d08);
}

static inline s32 obj_ang(Obj *o)
{
    return o->vt->f1C((char *)o + o->vt->d18);
}

static inline void obj_set_ang(Obj *o, s16 a)
{
    o->vt->f24((char *)o + o->vt->d20, a);
}

static inline Ctl *obj_ctl(Obj *o)
{
    return o->vt->f124((char *)o + o->vt->d120);
}

static inline s32 ctl_flags(Ctl *c)
{
    return c->vt->f34((char *)c + c->vt->d30);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *o, V3 *a, V3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline char *nome_por_modo(s32 modo)
{
    return modo == 1 ? D_003F8E8C : D_003F8E98;
}

/* o objeto entra como parâmetro à parte: assim o a0 é carregado antes da escolha dos nomes */
static inline s32 inicia_anim(Self *s, Obj *o)
{
    return FUN_001f4ba0(o, nome_por_modo(s->f40), nome_por_modo(s->f40), 1, 0x803, 0, 0.02f);
}

static inline char *nome_toque(s32 modo)
{
    return modo == 1 ? D_003F8EA0 : D_003F8EA4;
}

static inline void *toca_nome(Self *s, Obj *o)
{
    return lump_get_entry(*o->mgr, nome_toque(s->f40), 1);
}

void FUN_00234f80(Self *self)
{
    if (D_003F736C >= self->f34 - 1) {
        /* *& força a ordem do store de f34 antes da leitura de D_003F8EA0 (C30) */
        *&self->f34 = D_003F736C + inicia_anim(self, self->obj);
        {
            void *res = toca_nome(self, self->obj);
            FUN_00106a88(0.1f, self->obj->pool, res, 0x3801);
        }
        FUN_00137280(self->obj, self->obj->fAC - 2, 0, 0.1f);
        self->f30 = 1;
    } else {
        Hit h;
        V3 pos;

        if (self->f38 != 0 && !FUN_00108860(self->obj->pool, self->f180, self->f38, 1)) {
            self->f38 = 0;
            self->f3C = 1;
        }
        {
            s64 cor = (((s64)0x8002 << 20) | 0x8080) << 2;
            h.p = 0;
            FUN_00181bb8(&cor);
        }
        pos = *obj_pos(self->obj);
#ifdef __mips__
        FUN_00322300(&pos, obj_ang(self->obj), 300.0f, 75.0f, (s64)0x8000 << 21, &h, 0, 0.0f, 1);
#else
        FUN_00322300(&pos, obj_ang(self->obj), (s64)0x8000 << 21, &h, 0, 1, 300.0f, 75.0f, 0.0f);
#endif
        if (h.p == 0) {
            pos = *obj_pos(self->obj);
#ifdef __mips__
            FUN_00322300(&pos, obj_ang(self->obj), 300.0f, 75.0f, (s64)0x8000 << 18, &h, 0, 0.0f, 1);
#else
            FUN_00322300(&pos, obj_ang(self->obj), (s64)0x8000 << 18, &h, 0, 1, 300.0f, 75.0f, 0.0f);
#endif
        }
        FUN_00181bd0();
        self->f54 = 0.0f;
        if (h.p != 0) {
            Obj *alvo = h.p->obj;
            V3 *t = obj_pos(alvo);
            V3 *m = obj_pos(self->obj);
            f32 k;
            s32 ang;
            s32 dir;

            v3_set(&pos, t->x - m->x, t->y - m->y, t->z - m->z);
            if (sqrtf(pos.x * pos.x + pos.y * pos.y) >= 36.0f) {
                V3 zero;
                V3 p;
                V3 d;

                v3_set(&zero, 0.0f, 0.0f, 0.0f);
                FUN_001f8018(&self->f40, 0, &zero, 0);
                p = *obj_pos(alvo);
                p.z += 26.400002f;
                v3_sub(&d, &p, &zero);
                self->f54 = d.z / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            }
            k = 0.5f;
            ang = obj_ang(self->obj);
            dir = FUN_00142d70(pos.y, pos.x);
            if (ctl_flags(obj_ctl(self->obj)) & 1)
                k = 0.1f;
            obj_set_ang(self->obj, FUN_001440e0(ang, dir, k, -1.0f, -1.0f));
        }
        list_free_all(&h);
    }
}
