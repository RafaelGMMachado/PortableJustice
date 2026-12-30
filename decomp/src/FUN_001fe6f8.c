/* FUN_001fe6f8: SpellFlyingStrike, procura quem esta perto do punho do dono; no primeiro contato marca o
   impacto, toca o som e guarda a posicao. Devolve 1 se bateu. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Owner {
    char *vt;
    char p4[0xC];
    u8 size;            /* 0x010 */
    char p11[0x2C - 0x11];
    s32 id;             /* 0x02C */
    char p30[0xA8 - 0x30];
    char pool[4];       /* 0x0A8 */
    char pAC[0x260 - 0xAC];
    char **names;       /* 0x260 */
} Owner;

typedef struct Node { struct Node *next; s32 p4, p8; Owner *o; } Node;
typedef struct List { Node *head; } List;
/* No original a posicao e a lista ocupam o mesmo espaco da pilha. */
typedef union Slot { V3 a; List list; } Slot;

typedef struct FlyingStrike {
    char p0[0x10];
    Owner *o10;         /* 0x10 */
    char p14[0x30 - 0x14];
    Owner *o;           /* 0x30 */
    char p34[0x5C - 0x34];
    V3 hitPos;          /* 0x5C */
    s32 f68;            /* 0x68 */
    List list;          /* 0x6C */
    f32 f70;            /* 0x70 */
    f32 range;          /* 0x74 */
    char p78[0x8C - 0x78];
    s32 hit;            /* 0x8C */
} FlyingStrike;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }
static inline f32 o_height(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

typedef struct StrRef { char *p; } StrRef;
asm(".extern D_003F8ACC, 4");

extern s32 D_003F736C;
extern s64 D_003F7D88;
extern StrRef D_003F8ACC;
extern char D_003DB090[];

#ifdef __mips__
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
#else
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
#endif
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3, f32, s32, f32, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(BYREF(V3), f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern s64 actor_get_flags(void *);
extern f64 lib_fptodp(f32); /* float -> double (biblioteca) */
extern f64 lib_sqrt(f64); /* sqrt em double */
extern void debug_print(s32, char *, ...);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void list_free_all(List *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void list_free(List *l) { list_free_all(l); }

s32 FUN_001fe6f8(FlyingStrike *self)
{
    V3 p;
    Slot u;
    V3 tpos;
    f32 touch;
    f32 range;
    Node *n;

    v3_set(&p, 0.0f, 0.0f, 0.0f);
    touch = 48.0f * 48.0f;
    range = self->range;
    {
        void *m = m_10(o_138(self->o));

        u.a = *o_pos(self->o);
#ifdef __mips__
        FUN_0017e2c0(m, u.a, o_yaw(self->o), self->o->pool, 1, &p, 0, 1.0f);
#else
        FUN_0017e2c0(m, BYREF_ARG(u.a), o_yaw(self->o), self->o->pool, 1, &p, 0, 1.0f);
#endif
    }
    {
        s64 mask = D_003F7D88 | ((((s64)0x8002 << 20) | 0x8080) << 2);

        FUN_00181bb8(&mask);
        u.list.head = 0;
        tpos = *o_pos(self->o);
#ifdef __mips__
        FUN_00322348(tpos, range, 0, -1.0f, 0.0f, (s64)0x9000 << 21, &self->list, 0, 0, 0, 0);
#else
        FUN_00322348(BYREF_ARG(tpos), range, 0, -1.0f, 0.0f, (s64)0x9000 << 21, &self->list, 0, 0, 0, 0);
#endif
        FUN_00181bd0();
    }
    for (n = self->list.head; n; n = n->next) {
        Owner *t = n->o;
        f32 margin;

        if (actor_get_flags(t) & 0x800000)
            continue;
        if (actor_get_flags(t) & 0x40000000)
            continue;
        margin = 48.0f;
        tpos = *o_pos(t);
        if (tpos.z - margin <= p.z && p.z <= tpos.z + o_height(t) + margin) {
            f32 dx = tpos.x - p.x;
            f32 dy = tpos.y - p.y;
            f32 d2 = dx * dx + dy * dy;

            if (d2 <= touch + o_rad(t) * o_rad(t)) {
                debug_print(0x40, D_003DB090, lib_sqrt(lib_fptodp(d2)), t->id, lib_fptodp(o_rad(t)),
                             lib_fptodp((f32)t->size), D_003F736C);
                self->hit = 1;
                FUN_001a43f8(lump_get_entry(self->o10->names[0], D_003F8ACC.p, 1), self->o10, 1.0f);
                self->hitPos = p;
                list_free(&u.list);
                return 1;
            }
        }
    }
    list_free_all(&self->list);
    list_free(&u.list);
    return 0;
}
