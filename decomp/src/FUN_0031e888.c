/* FUN_0031e888: fábrica de entidades. Compara `name` com as classes conhecidas e constrói o objeto; as demais
 * são resolvidas pelo banco de dados (D_003F7540). Nomes e papéis são hipóteses. */
#include "../include/common.h"

asm(".extern D_003FA050, 8");
asm(".extern D_003FA058, 8");

typedef struct V3 { f32 x, y, z; } V3;
/* g++ 2.95: entrada de vtable = { delta, index, função } */
struct VEnt { s16 delta; s16 index; void *fn; };
struct VT0 { s16 off; s16 index; void *ti; };
typedef struct Obj { struct VEnt *vt; char p4[0x28]; char *name; char p30[0xB8]; s32 fE8; } Obj;
struct Db { struct VEnt *vt; };
struct Key { s32 name; s32 hash; s32 pad[2]; };
struct Cfg { char p0[0x70]; s32 f70; };
typedef s32 (*FindFn)(void *, struct Key *, struct Key *, struct Key *);

extern char D_003BBE38[];
extern char D_003EC038[];
extern char D_003EC050[];
extern char D_003EC068[];
extern char D_003EC080[];
extern char D_003EC0E0[];
extern char D_003EC1A0[];
extern char D_003EC1B0[];
extern char D_003EC1C0[];
extern char D_003EC1D0[];
extern char D_003EC1E0[];
extern char D_003EC1F0[];
extern char D_003EC200[];
extern char D_003EC210[];
extern char D_003EC220[];
extern char D_003EC230[];
extern char D_003EC240[];
extern char D_003EC250[];
extern char D_003EC260[];
extern char D_003EC278[];
extern char D_003EC288[];
extern char D_003EC298[];
extern char D_003EC2A8[];
extern char D_003EC2B8[];
extern char D_003EC2C8[];
extern char D_003EC2D8[];
extern char D_003EC2E8[];
extern char D_003EC2F8[];
extern char D_003EC310[];
extern char D_003EC320[];
extern char D_003EC330[];
extern char D_003EC340[];
extern char D_003EC350[];
extern char D_003EC360[];
extern char D_003EC370[];
extern char D_003EC380[];
extern char D_003EC390[];
extern char D_003EC3A0[];
extern char D_003EC3B0[];
extern char D_003EC3C0[];
extern char D_003EC3D0[];
extern char D_003EC3E0[];
extern char D_003EC3F0[];
extern char D_003EC400[];
extern char D_003EC410[];
extern char D_003EC420[];
extern char D_003EC430[];
extern char D_003EC448[];
extern char D_003EC458[];
extern char D_003EC470[];
extern char D_003EC480[];
extern char D_003EC490[];
extern char D_003EC4A0[];
extern char D_003EC4B0[];
extern char D_003EC4C0[];
extern char D_003EC4D0[];
extern char D_003EC4E0[];
extern char D_003EC4F0[];
extern char D_003EC508[];
extern char D_003EC518[];
extern char D_003EC528[];
extern char D_003EC538[];
extern char D_003EC548[];
extern char D_003EC558[];
extern char D_003EC568[];
extern char D_003EC578[];
extern char D_003EC588[];
extern char D_003EC598[];
extern char D_003EC5A8[];
extern char D_003EC5B8[];
extern char D_003EC5C8[];
extern char D_003EC5D8[];
extern char D_003EC5E8[];
extern char D_003EC5F8[];
extern char D_003EC608[];
extern char D_003EC618[];
extern char D_003EC628[];
extern char D_003EC640[];
extern char D_003EC650[];
extern char D_003EC660[];
extern char D_003EC670[];
extern char D_003EC680[];
extern char D_003EC690[];
extern char D_003EC6A0[];
extern char D_003EC6B0[];
extern char D_003EC6C0[];
extern char D_003EC6D0[];
extern char D_003EC6E0[];
extern char D_003EC6F0[];
extern char D_003EC718[];
extern u32 D_003F6EB0;
extern u32 D_003F7278;
extern struct Cfg *D_003F7368;
extern struct Db *D_003F7540;
extern char D_003F9F28[];
extern char D_003F9F30[];
extern char D_003F9F40[];
extern char D_003F9F48[];
extern char D_003F9F58[];
extern char D_003F9F88[];
extern char D_003F9FD8[];
extern char D_003F9FE0[];
extern char D_003F9FE8[];
extern char D_003F9FF0[];
extern char D_003F9FF8[];
extern char D_003FA000[];
extern char D_003FA008[];
extern char D_003FA010[];
extern char D_003FA018[];
extern char D_003FA020[];
extern char D_003FA028[];
extern char D_003FA030[];
extern char D_003FA038[];
extern char D_003FA040[];
extern char D_003FA048[];
extern char D_003FA050[8];
extern char D_003FA058[8];
extern char D_003FA060[];
extern char D_003FA068[];
extern char D_003FA070[];
extern char D_003FA078[];
extern char D_003FA080[];
extern s32 D_003FABF8;
extern void *D_003FBB98;
extern char D_00575A21[];

extern f32 sqrtf(f32);
extern Obj *FUN_001002c0(void *, char *, V3, s32, char **);
extern void FUN_0010a340(s32, char *, V3, s32, char **);
extern Obj *FUN_00111828(void *, char *, V3, char **);
extern void FUN_00119a28(char **);
extern void FUN_00121e00(Obj *);
extern void FUN_001233b0(Obj *, s32);
extern void FUN_00125360(Obj *, V3, V3);
extern void FUN_00128400(Obj *, s32, s32, s32);
extern void FUN_001288a8(Obj *);
extern void FUN_001296e8(Obj *, s32, s32, s32, s32);
extern void FUN_00129bd0(void *, V3);
extern void FUN_0012a3e0(Obj *, f32, f32, f32, f32);
extern void FUN_0012af60(Obj *, s32, s64, f32, f32);
extern void FUN_00135d40(Obj *, f32);
extern s32 FUN_00148358(char *);
extern Obj *FUN_00149ea8(void *, V3, s32, char **);
extern void FUN_0015e4c0(void);
extern void FUN_001666a8(V3, s32, char **);
extern void FUN_00176ec0(char *);
extern void *FUN_0017b380(s32);
extern s32 FUN_00180d48(void *);
extern void FUN_00183178(Obj *);
extern char *FUN_00185588(char **, char *, s32);
extern Obj *FUN_00188550(Obj *, char *, V3, char **);
extern char *FUN_001889d8(Obj *, char *, s32);
extern s64 FUN_00188fc8(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern s32 FUN_0019a250(void);
extern void FUN_001a74d8(struct Key *, char *);
extern Obj *FUN_001b3728(void *, V3, s32, char **);
extern Obj *FUN_001b3a70(void *, V3, char **);
extern Obj *FUN_001b3b18(void *, V3, char **);
extern void FUN_002537d8(void *);
extern void FUN_00253af8(char **, V3);
extern void FUN_00258c58(Obj *);
extern void FUN_0025a200(void *, Obj *);
extern void FUN_00265ed0(Obj *);
extern Obj *FUN_002674d8(void *, char *, V3, char **);
extern Obj *FUN_00268320(void *, char *, V3, char **);
extern Obj *FUN_002689e0(void *, char *, V3, char **);
extern Obj *FUN_00268ff8(void *, char *, V3, char **);
extern Obj *FUN_0026a888(void *, char *, V3);
extern Obj *FUN_0026bb60(void *, char *, V3, char **);
extern Obj *FUN_0026f910(void *, char *, V3, s32, char **);
extern Obj *FUN_00271c70(void *, char *, V3, s32, char **);
extern Obj *FUN_002725d8(void *, char *, V3, char **);
extern Obj *FUN_0027a188(void *, char *, V3);
extern Obj *FUN_0027a438(void *, char *, V3);
extern Obj *FUN_002a0e30(V3, char **);
extern Obj *FUN_002a2ad0(void *, char *, V3, char **);
extern Obj *FUN_002a3328(void *, char *, V3, char **);
extern Obj *FUN_002a3e80(void *, char *, V3, char **);
extern void FUN_002a40e0(void *, char *, s32);
extern Obj *FUN_002a4660(void *, char *, V3, char **);
extern Obj *FUN_002a5f80(void *, char *, V3, char **);
extern void FUN_002a6a40(Obj *);
extern Obj *FUN_002a7b08(void *, char **, V3, s32, s32);
extern Obj *FUN_002a93f8(void *, char *, V3, char **, s32);
extern Obj *FUN_002abc78(void *, char *, V3, char **);
extern Obj *FUN_002ac188(void *, char *, V3, char **);
extern Obj *FUN_002ac680(void *, char *, V3, char **);
extern Obj *FUN_002ac9a8(void *, char *, V3, char **);
extern Obj *FUN_002ad290(void *, char *, V3, char **);
extern Obj *FUN_002ad938(void *, char *, s32, V3, char **);
extern Obj *FUN_002afa58(void *, char *, s32, V3, char **);
extern Obj *FUN_002b0888(void *, char *, s32, V3, char **);
extern Obj *FUN_002b1410(void *, char *, s32, V3, char **);
extern Obj *FUN_002b2208(void *, char *, s32, V3, char **);
extern Obj *FUN_002b2fe8(void *, char *, V3, char **);
extern Obj *FUN_002b3830(void *, char *, V3, char **);
extern Obj *FUN_002b3f18(void *, char *, V3, char **);
extern Obj *FUN_002b4370(void *, char *, V3, s32, char **);
extern Obj *FUN_002b4ab0(void *, V3, char **);
extern Obj *FUN_002b50a8(void *, V3, char *, char **, s32);
extern void *FUN_002b5428(void *, V3);
extern Obj *FUN_002c0018(void *, char *, V3, char **);
extern Obj *FUN_002c0190(void *, char *, V3, s32, char **);
extern Obj *FUN_002c0f90(void *, char *, V3, char **);
extern Obj *FUN_002c2378(void *, char *, V3, s32, char **);
extern Obj *FUN_002c3508(void *, char *, V3, s32, char **);
extern Obj *FUN_002c9a10(char *, V3, s32, char **);
extern Obj *FUN_002d7228(void *, char *, V3, char **);
extern Obj *FUN_002e1aa8(void *, char *, V3, char **);
extern Obj *FUN_002fb9b8(void *, char *, V3, s32, char **);
extern Obj *FUN_002fe2b8(void *, char *, V3, s32, char **);
extern Obj *FUN_003096b0(void *, char *, V3, s32, char **);
extern Obj *FUN_0030bc90(void *, char *, V3, s32, char **);
extern Obj *FUN_0030c568(void *, char *, V3, s32, char **);
extern Obj *FUN_0030ce08(void *, char *, s32, V3, char **);
extern Obj *FUN_0030f7a8(void *, char *, V3, char **);
extern Obj *FUN_00316b90(void *, char *, V3, char **);
extern Obj *FUN_00318498(void *, char *, V3, s32, char **);
extern Obj *FUN_0031e190(void *, V3, s32, char **);
extern Obj *FUN_0031e598(void *, V3);
extern Obj *FUN_0031e6a0(void *, V3);
extern Obj *FUN_0031e7a8(void *, V3);
extern s32 FUN_00320c98(char *);
extern Obj *FUN_00320d80(void *, V3, char **);
extern Obj *FUN_003214c0(void *, V3, char **);
extern Obj *FUN_003220c8(void *, char *, char *, V3);
extern s32 FUN_00345a88(f32);
extern void *FUN_00346850(void *, void *, s32, void *, void *, void *);
extern s32 FUN_00374f74(char *, char *);
extern s32 FUN_00378d18(char *, char *);
extern s32 FUN_00378da0(char *, char *, s32);
extern char *FUN_00378eb8(char *, char *);
extern void FUN_00380ec0(s32, char *, ...);
extern void FUN_003887f0(void);
extern void FUN_00394968(void);
extern void FUN_00395a68(void);
extern void FUN_00398370(void);

#define NEW(size) FUN_0017b380(size)
#define IS(s) (FUN_00378d18(name, s) == 0)
#define VCALL0(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))_o->vt[n].fn)((char *)_o + _o->vt[n].delta); })
#define VCALL(T, o, n, P, arg) ({ Obj *_o = (Obj *)(o); ((T (*)P)_o->vt[n].fn)((char *)_o + _o->vt[n].delta, arg); })

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline struct Db *get_db(void)
{
    if (D_003F7540 == 0)
        FUN_0015e4c0();
    return D_003F7540;
}

/* Consulta { nome, campo, tabela } ao banco de dados do jogo: a busca (vt[15]) é macro e a leitura é inline,
 * como em FUN_001ac028. */
#define FIND_VALUE(found, name, field, table)                        \
    {                                                                \
        struct Db *db = get_db();                                    \
        struct VEnt *e = &db->vt[15];                                \
        void *self = (char *)db + e->delta;                          \
                                                                     \
        FUN_001a74d8(&k0, name);                                     \
        FUN_001a74d8(&k1, field);                                    \
        FUN_001a74d8(&k2, table);                                    \
        found = ((FindFn)e->fn)(self, &k0, &k1, &k2);                \
    }

#define READ_VALUE(fname, T, n)                                      \
static inline T fname(char *name, char *field, char *table)          \
{                                                                    \
    struct Db *db = get_db();                                        \
    struct VEnt *e = &db->vt[n];                                     \
    void *self = (char *)db + e->delta;                              \
    struct Key k0, k1, k2;                                           \
                                                                     \
    FUN_001a74d8(&k0, name);                                         \
    FUN_001a74d8(&k1, field);                                        \
    FUN_001a74d8(&k2, table);                                        \
    return ((T (*)(void *, struct Key *, struct Key *, struct Key *))e->fn)(self, &k0, &k1, &k2); \
}

READ_VALUE(read_float, f32, 10)
READ_VALUE(read_int, s32, 11)
READ_VALUE(read_string, char *, 12)

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

#define add_flags(o, flags) FUN_00188fd0(o, FUN_00188fc8(o) | (flags))
#define clear_flags(o, flags) FUN_00188fd0(o, FUN_00188fc8(o) & ~(flags))

/* dynamic_cast do g++ 2.95 */
static inline void *dyncast(Obj *o, void *type)
{
    struct VT0 *vt = *(struct VT0 **)o;

    return FUN_00346850(vt->ti, type, 1, (char *)o + vt->off, FUN_003887f0, o);
}

/* construtor inline de uma classe derivada de FUN_00188550 */
static inline Obj *new_3BBE38(Obj *o, char *name, V3 *pos, char **env)
{
    V3 p = *pos;

    FUN_00188550(o, name, p, env);
    o->vt = (struct VEnt *)D_003BBE38;
    FUN_00258c58(o);
    return o;
}

/* Cria a entidade de classe `name` em `pos`, com rotação `yaw` e as propriedades `env` ("nome=valor").
 * Nomes são hipóteses. */
Obj *FUN_0031e888(char *name, V3 pos, s16 yaw, char **env)
{
    Obj *obj = 0;

    if (!(FUN_0019a250() || FUN_00148358(D_003EC1A0)) || FUN_00320c98(name) == 1)
        yaw -= 0x4000;

    if (IS(D_003EC1B0)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        add_flags(obj, 0x4000000000L);
        FUN_0025a200(&D_003FBB98, obj);
        FUN_00121e00(obj);
    } else if (IS(D_003EC1C0)) {
        char *a = FUN_00185588(env, D_003EC1D0, 0);
        char *b = FUN_00185588(env, D_003EC1E0, 0);

        obj = FUN_003220c8(NEW(0x60), a, b, pos);
    } else if (IS(D_003EC1F0)) {
        obj = FUN_003214c0(NEW(0x78), pos, env);
    } else if (IS(D_003EC200)) {
        obj = FUN_002674d8(NEW(0x2C0), name, pos, env);
        if (obj)
            FUN_001288a8(obj);
    } else if (IS(D_003EC210)) {
        obj = FUN_00320d80(NEW(0xA8), pos, env);
    } else if (IS(D_003EC220)) {
        obj = FUN_003096b0(NEW(0x530), name, pos, yaw, env);
    } else if (IS(D_003F9FD8)) {
        obj = FUN_002b2fe8(NEW(0x260), name, pos, env);
    } else if (IS(D_003F9F30)) {
        obj = FUN_001002c0(NEW(0x60), name, pos, yaw, env);
    } else if (IS(D_003EC230)) {
        obj = FUN_002c0018(NEW(0x98), name, pos, env);
        add_flags(obj, 0x200);
        FUN_001296e8(obj, 0, 0xE, 0, 1);
    } else if (FUN_00378eb8(name, D_003F9FE0) || IS(D_003EC240) || FUN_00378eb8(name, D_003EC250)) {
        obj = FUN_002c9a10(name, pos, yaw, env);
    } else if (IS(D_003EC260)) {
        obj = FUN_002c0018(NEW(0x98), name, pos, 0);
        if (obj) {
            V3 a;
            V3 b;

            add_flags(obj, 0x21A00);
            VCALL(s32, obj, 4, (void *, s32), yaw);
            v3_set(&a, 0.0f, 0.0f, 1.0f);
            v3_set(&b, 0.0f, 0.0f, 0.0f);
            FUN_00125360(obj, a, b);
        }
    } else if (IS(D_003EC278)) {
        obj = FUN_002ac188(NEW(0x150), name, pos, env);
    } else if (IS(D_003EC288)) {
        obj = FUN_00271c70(NEW(0x2E0), name, pos, yaw, env);
    } else if (IS(D_003EC298)) {
        obj = FUN_002d7228(NEW(0x1A0), name, pos, env);
    } else if (IS(D_003EC2A8)) {
        obj = FUN_002a93f8(NEW(0x188), name, pos, env, 0x41);
    } else if (IS(D_003EC2B8)) {
        obj = FUN_002a93f8(NEW(0x188), name, pos, env, 0x42);
    } else if (IS(D_003EC2C8)) {
        obj = FUN_002a93f8(NEW(0x188), name, pos, env, 0x43);
    } else if (IS(D_003EC2D8)) {
        obj = FUN_002a93f8(NEW(0x188), name, pos, env, 0x44);
        if (FUN_00378d18(D_00575A21, D_003F9FE8) == 0) {
            V3 target;
            V3 d;

            v3_set(&target, 1139.0f, 1624.0f, 0.0f);
            v3_set(&d, target.x - pos.x, target.y - pos.y, target.z - pos.z);
            if (sqrtf(d.x * d.x + d.y * d.y) < 60.0f)
                FUN_00129bd0(FUN_002b5428(NEW(0x68), pos), pos);
        }
    } else if (IS(D_003EC2E8)) {
        obj = FUN_002a93f8(NEW(0x188), name, pos, env, 0x45);
    } else if (IS(D_003EC2F8)) {
        obj = FUN_002abc78(NEW(0xE0), name, pos, env);
    } else if (FUN_00378eb8(name, D_003EC310) || FUN_00378eb8(name, D_003EC320)) {
        obj = FUN_002ad290(NEW(0x118), name, pos, env);
    } else if (IS(D_003EC330)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        if (obj) {
            add_flags(obj, 0x1000000000L);
            FUN_00121e00(obj);
        }
    } else if (IS(D_003EC340)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        if (obj) {
            f32 radius = 100.0f;
            s32 found;
            struct Key k0, k1, k2;

            FIND_VALUE(found, D_003EC350, obj->name, D_003F9FF0)
            if (found)
                radius = read_float(D_003EC350, obj->name, D_003F9FF0);
            FUN_0012af60(obj, 0, 0x800000000L, 120.0f, radius);
        }
    } else if (IS(D_003EC360)) {
        obj = FUN_002a2ad0(NEW(0x128), name, pos, env);
    } else if (IS(D_003EC370)) {
        obj = FUN_002c0f90(NEW(0xD8), name, pos, env);
        if (obj) {
            add_flags(obj, 0x1000);
            FUN_001233b0(obj, 1);
        }
    } else if (IS(D_003EC380)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        if (obj) {
            add_flags(obj, 0x1000);
            FUN_00128400(obj, 1, 0x78, 2);
            FUN_00128400(obj, 2, 0x78, 0);
            FUN_00128400(obj, 3, 0x78, 4);
            FUN_00128400(obj, 4, 0x78, 0);
        }
    } else if (IS(D_003EC390)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        if (obj) {
            add_flags(obj, 0x1000);
            FUN_001233b0(obj, 2);
        }
    } else if (IS(D_003EC3A0)) {
        obj = FUN_002a3e80(NEW(0x180), name, pos, env);
        if (obj) {
            FUN_002a40e0(dyncast(obj, FUN_00398370), D_003EC3B0, 0x1001);
            FUN_0012a3e0(obj, 13.5f, 10.0f, 0.0f, 30.0f);
        }
    } else if (IS(D_003EC3C0)) {
        obj = FUN_0030c568(NEW(0xB0), name, pos, yaw, env);
        if (obj) {
            FUN_00128400(obj, 0, 0x78, 2);
            FUN_00128400(obj, 1, 0x78, 4);
        }
    } else if (IS(D_003EC3D0)) {
        obj = FUN_002ac9a8(NEW(0x148), name, pos, env);
    } else if (IS(D_003EC3E0)) {
        obj = FUN_002ac680(NEW(0x2E0), name, pos, env);
        if (obj) {
            add_flags(obj, 0x1000000000L);
            FUN_00121e00(obj);
        }
    } else if (IS(D_003EC3F0)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        if (obj) {
            s32 i;

            for (i = 0; i < 6; i++) {
                u16 n = rnd() % 12;

                if (i & 1)
                    FUN_00128400(obj, n, 0x78, 0);
                else
                    FUN_00128400(obj, n, 0x78, 1);
            }
        }
    } else if (IS(D_003EC400)) {
        obj = FUN_002a4660(NEW(0x1D0), name, pos, env);
    } else if (IS(D_003EC410)) {
        obj = FUN_002b4370(NEW(0x2F0), name, pos, yaw, env);
        if (obj) {
            add_flags(obj, 0x1000002000L);
            FUN_00121e00(obj);
        }
    } else if (IS(D_003EC420)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        if (obj) {
            s32 i;

            for (i = 2; i < 8; i++) {
                s32 t = rnd() % 60 * 3 + 60;

                FUN_00128400(obj, i, t, rnd() % 2 ? 0 : 1);
            }
        }
    } else if (IS(D_003EC430)) {
        obj = FUN_002e1aa8(NEW(0x2E0), name, pos, env);
    } else if (IS(D_003EC448)) {
        obj = FUN_002ad290(NEW(0x118), name, pos, env);
    } else if (IS(D_003EC458)) {
        obj = FUN_002725d8(NEW(0xC8), name, pos, env);
    } else if (IS(D_003F9FF8)) {
        obj = FUN_002b2208(NEW(0xA8), name, yaw, pos, env);
    } else if (IS(D_003EC038)) {
        obj = FUN_0031e598(NEW(0x58), pos);
    } else if (IS(D_003EC050)) {
        obj = FUN_0031e6a0(NEW(0x58), pos);
    } else if (IS(D_003EC068)) {
        obj = FUN_0031e7a8(NEW(0x58), pos);
    } else if (IS(D_003EC080)) {
        D_003F6EB0 = (s32)pos.x | ((s32)pos.y << 8) | ((s32)pos.z << 16) | 0x80000000;
    } else if (IS(D_003EC0E0)) {
        FUN_00119a28(env);
    } else if (IS(D_003EC470)) {
        obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        if (obj)
            FUN_00135d40(obj, 0.05f);
    } else if (IS(D_003FA000)) {
        obj = FUN_00149ea8(NEW(0x4B8), pos, yaw, env);
    } else if (IS(D_003EC480)) {
        obj = FUN_0030ce08(NEW(0x180), name, yaw, pos, env);
    } else if (IS(D_003FA008)) {
        obj = FUN_002b1410(NEW(0xB0), name, yaw, pos, env);
    } else if (IS(D_003EC490)) {
        obj = FUN_002afa58(NEW(0xA8), name, yaw, pos, env);
    } else if (IS(D_003F9F40)) {
        obj = FUN_002b4ab0(NEW(0x60), pos, env);
    } else if (IS(D_003F9F28)) {
        FUN_001666a8(pos, yaw, env);
    } else if (IS(D_003FA010)) {
        obj = FUN_002a3e80(NEW(0x180), name, pos, env);
        if (obj) {
            FUN_002a40e0(dyncast(obj, FUN_00398370), D_003EC4A0, 0x1001);
            add_flags(obj, 0x200);
        }
    } else if (IS(D_003EC4B0)) {
        s32 n;

        obj = FUN_002a3e80(NEW(0x180), name, pos, env);
        add_flags(obj, 0x200);
        n = FUN_00180d48(VCALL0(void *, VCALL0(Obj *, obj, 39), 2));
        if (n > 0) {
            s32 step = n / 3;
            s32 i;

            for (i = 0; i < 3; i++)
                FUN_001296e8(obj, 6, n, i * step, 0);
        }
    } else if (IS(D_003F9F48)) {
        obj = FUN_002ad938(NEW(0x70), name, yaw, pos, env);
    } else if (IS(D_003EC4C0)) {
        obj = FUN_002b0888(NEW(0xB8), name, yaw, pos, env);
    } else if (IS(D_003EC4D0)) {
        obj = FUN_00268320(NEW(0x338), D_003FA018, pos, env);
        FUN_002a6a40(obj);
    } else if (IS(D_003EC4E0)) {
        obj = FUN_002a5f80(NEW(0xD0), D_003FA020, pos, env);
    } else if (IS(D_003EC4F0)) {
        obj = FUN_002a7b08(NEW(0x78), env, pos, yaw, 1);
    } else if (IS(D_003EC508)) {
        obj = FUN_002b50a8(NEW(0x60), pos, name, env, yaw);
    } else if (IS(D_003EC518)) {
        FUN_00253af8(env, pos);
    } else if (IS(D_003EC528)) {
        obj = FUN_002a3328(NEW(0xA0), name, pos, env);
    } else if (IS(D_003EC538)) {
        obj = FUN_0031e190(NEW(0x58), pos, yaw, env);
    } else if (IS(D_003EC548)) {
        obj = new_3BBE38(NEW(0x58), name, &pos, env);
    } else if (IS(D_003EC558)) {
        obj = FUN_001b3728(NEW(0x58), pos, D_003F7368->f70 ? yaw : 0, env);
    } else if (IS(D_003EC568)) {
        obj = FUN_002b3830(NEW(0xA8), name, pos, env);
    } else if (IS(D_003FA028)) {
        obj = FUN_001b3b18(NEW(0x88), pos, env);
    } else if (IS(D_003EC578)) {
        obj = FUN_001b3a70(NEW(0x60), pos, env);
    } else if (FUN_00378da0(name, D_003FA030, 7) == 0 && (name[7] == 0 || name[8] == 0)) {
        obj = FUN_00268ff8(NEW(0x2C0), name, pos, env);
    } else if (IS(D_003EC588) || IS(D_003EC598)) {
        FUN_0010a340(D_003FABF8, FUN_00185588(env, D_003F9F58, 0), pos, yaw, env);
    } else if (FUN_00378eb8(name, D_003EC5A8)) {
        obj = FUN_00111828(NEW(0x108), name, pos, env);
    } else if (IS(D_003FA038)) {
        obj = FUN_002a0e30(pos, env);
    } else if (IS(D_003EC5B8)) {
        f32 speed = 500.0f;

        obj = FUN_002fe2b8(NEW(0x110), D_003EC5C8, pos, yaw, env);
        clear_flags(obj, 0x200);
        VCALL(void, VCALL0(Obj *, obj, 41), 10, (void *, f32), speed);
        VCALL(void, VCALL0(Obj *, obj, 41), 8, (void *, f32), speed);
        obj->fE8 = 4;
        VCALL(s32, obj, 4, (void *, s32), yaw);
        FUN_00176ec0(D_003EC5D8);
        FUN_00176ec0(D_003EC5E8);
        FUN_00265ed0(obj);
        return obj;
    } else if (IS(D_003EC5C8)) {
        obj = FUN_002fe2b8(NEW(0x110), name, pos, yaw, env);
    } else if (IS(D_003EC5F8)) {
        obj = FUN_002fb9b8(NEW(0x298), name, pos, yaw, env);
    } else if (IS(D_003FA040)) {
        obj = FUN_0030f7a8(NEW(0x3E0), name, pos, env);
    } else if (IS(D_003EC608)) {
        obj = FUN_00316b90(NEW(0x3D0), name, pos, env);
    } else if (IS(D_003EC618)) {
        obj = FUN_002b3f18(NEW(0x2D8), name, pos, env);
    } else if (IS(D_003EC628)) {
        obj = FUN_00318498(NEW(0x498), name, pos, yaw, env);
    } else if (IS(D_003EC640)) {
        obj = FUN_002c2378(NEW(0x4A8), name, pos, yaw, env);
    } else if (IS(D_003EC650)) {
        obj = FUN_002c3508(NEW(0x490), name, pos, yaw, env);
    } else if (IS(D_003FA048)) {
        obj = FUN_0030bc90(NEW(0x178), name, pos, yaw, env);
    } else {
        char *kind = 0;
        s32 breakable = 0;
        s32 isBB = 0;
        s32 isC0 = 0;
        s32 known;
        s32 found;
        struct Key k0, k1, k2;

        FIND_VALUE(found, D_003EC660, name, D_003FA050)
        if (found) {
            struct Key unused[3]; /* só reserva pilha: as chaves da leitura ficam acima dela, como no original */

            kind = read_string(D_003EC660, name, D_003FA050);
        }
        FIND_VALUE(found, D_003EC660, name, D_003FA058)
        if (found)
            breakable = read_int(D_003EC660, name, D_003FA058) != 0;
        FIND_VALUE(found, D_003EC660, name, D_003EC670)
        if (found)
            isBB = read_int(D_003EC660, name, D_003EC670) != 0;
        FIND_VALUE(found, D_003EC660, name, D_003EC680)
        if (found)
            isC0 = read_int(D_003EC660, name, D_003EC680) != 0;
        FIND_VALUE(found, D_003EC660, name, D_003F9F88)
        known = 0;
        if (found)
            known = 1;
        if (isBB) {
            s32 special = 0;

            FIND_VALUE(found, D_003EC690, name, D_003FA060)
            if (found) {
                if (read_int(D_003EC690, name, D_003FA060))
                    special = 1;
            }
            if (special)
                obj = FUN_0026f910(NEW(0x228), name, pos, yaw, env);
            else
                obj = FUN_0026bb60(NEW(0x118), name, pos, env);
        } else if (isC0) {
            obj = FUN_002c0f90(NEW(0xD8), name, pos, env);
        } else {
            if (kind) {
                if (FUN_00378d18(kind, D_003EC6A0) == 0) {
                    obj = FUN_002c0190(NEW(0x488), name, pos, yaw, env);
                    goto created;
                } else if (FUN_00378d18(kind, D_003FA068) == 0) {
                    obj = FUN_0027a438(NEW(0xB8), name, pos);
                    FUN_002537d8(obj ? dyncast(obj, FUN_00395a68) : 0);
                    goto created;
                } else if (FUN_00378d18(kind, D_003FA070) == 0) {
                    obj = FUN_0026a888(NEW(0xF8), name, pos);
                    FUN_002537d8(obj ? dyncast(obj, FUN_00394968) : 0);
                    goto created;
                } else if (FUN_00378d18(kind, D_003EC6B0) == 0) {
                    obj = FUN_00268320(NEW(0x338), name, pos, env);
                    goto created;
                } else if (FUN_00378d18(kind, D_003EC6C0) == 0) {
                    obj = FUN_002689e0(NEW(0x1C8), name, pos, env);
                    goto created;
                } else if (FUN_00378d18(kind, D_003FA078) == 0) {
                    obj = FUN_002674d8(NEW(0x2C0), name, pos, env);
                    goto created;
                }
            }
            if (breakable) {
                obj = FUN_0027a188(NEW(0xB8), name, pos);
            } else if (known) {
                obj = FUN_002c0018(NEW(0x98), name, pos, env);
                add_flags(obj, 0x200);
                if (FUN_00374f74(name, D_003EC6D0) == 0)
                    FUN_00183178(obj);
            }
        }
    }
created:
    if (obj) {
        obj->name = name;
        VCALL(s32, obj, 4, (void *, s32), yaw);
        FUN_00265ed0(obj);
        if (FUN_001889d8(obj, D_003EC6E0, 0)) {
            Obj *child = FUN_0031e888(FUN_001889d8(obj, D_003EC6E0, 0), pos, yaw, 0);

            if (child)
                FUN_00188fd0(child, 0x2004000200L);
        }
    }
    FUN_00380ec0(0x80, D_003EC6F0, name, FUN_00345a88(pos.x), FUN_00345a88(pos.y), FUN_00345a88(pos.z),
                 obj ? D_003FA080 : D_003EC718);
    return obj;
}
