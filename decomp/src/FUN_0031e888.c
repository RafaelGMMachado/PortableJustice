/* FUN_0031e888: fábrica de entidades. Compara `name` com as classes conhecidas e constrói o objeto; as demais
 * são resolvidas pelo banco de dados (D_003F7540). Nomes e papéis são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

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
#ifdef __mips__
extern Obj *Blocker_construct(void *, char *, V3, s32, char **);
extern void FUN_0010a340(s32, char *, V3, s32, char **);
extern Obj *CheckPoint_construct(void *, char *, V3, char **);
#else
extern Obj *Blocker_construct(void *, char *, BYREF(V3), s32, char **);
extern void FUN_0010a340(s32, char *, BYREF(V3), s32, char **);
extern Obj *CheckPoint_construct(void *, char *, BYREF(V3), char **);
#endif
extern void FUN_00119a28(char **);
extern void FUN_00121e00(Obj *);
extern void FUN_001233b0(Obj *, s32);
#ifdef __mips__
extern void FUN_00125360(Obj *, V3, V3);
#else
extern void FUN_00125360(Obj *, BYREF(V3), BYREF(V3));
#endif
extern void FUN_00128400(Obj *, s32, s32, s32);
extern void FUN_001288a8(Obj *);
extern void FUN_001296e8(Obj *, s32, s32, s32, s32);
#ifdef __mips__
extern void FUN_00129bd0(void *, V3);
#else
extern void FUN_00129bd0(void *, BYREF(V3));
#endif
extern void FUN_0012a3e0(Obj *, f32, f32, f32, f32);
#ifdef __mips__
extern void FUN_0012af60(Obj *, s32, s64, f32, f32);
extern void FUN_00135d40(Obj *, f32);
#else
extern void FUN_0012af60(Obj *, f32, f32, s32, TargetMask);
extern void FUN_00135d40(f32, Obj *);
#endif
extern s32 FUN_00148358(char *);
#ifdef __mips__
extern Obj *StaticFire_construct_00149ea8(void *, V3, s32, char **);
#else
extern Obj *StaticFire_construct_00149ea8(void *, BYREF(V3), s32, char **);
#endif
extern void gads_manager_create(void);
#ifdef __mips__
extern void FUN_001666a8(V3, s32, char **);
#else
extern void FUN_001666a8(BYREF(V3), s32, char **);
#endif
extern void lump_get(char *);
extern void *FUN_0017b380(s32);
extern s32 FUN_00180d48(void *);
extern void FUN_00183178(Obj *);
extern char *FUN_00185588(char **, char *, s32);
#ifdef __mips__
extern Obj *GameObject_construct_00188550(Obj *, char *, V3, char **);
#else
extern Obj *GameObject_construct_00188550(Obj *, char *, BYREF(V3), char **);
#endif
extern char *FUN_001889d8(Obj *, char *, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern s32 FUN_0019a250(void);
extern void string_key_make(struct Key *, char *);
#ifdef __mips__
extern Obj *PushTrigger_construct(void *, V3, s32, char **);
extern Obj *TriggerParams_construct(void *, V3, char **);
extern Obj *Trigger_construct(void *, V3, char **);
#else
extern Obj *PushTrigger_construct(void *, BYREF(V3), s32, char **);
extern Obj *TriggerParams_construct(void *, BYREF(V3), char **);
extern Obj *Trigger_construct(void *, BYREF(V3), char **);
#endif
extern void FUN_002537d8(void *);
#ifdef __mips__
extern void FUN_00253af8(char **, V3);
#else
extern void FUN_00253af8(char **, BYREF(V3));
#endif
extern void FUN_00258c58(Obj *);
extern void handle_set(void *, Obj *);
extern void FUN_00265ed0(Obj *);
#ifdef __mips__
extern Obj *CritterActor_construct(void *, char *, V3, char **);
extern Obj *TileActor_construct(void *, char *, V3, char **);
extern Obj *BehaviorlessTileActor_construct(void *, char *, V3, char **);
extern Obj *Weather_construct(void *, char *, V3, char **);
extern Obj *BoostProp_construct(void *, char *, V3);
extern Obj *Breakable_construct(void *, char *, V3, char **);
extern Obj *BreakableCar_construct(void *, char *, V3, s32, char **);
extern Obj *PoliceCar_construct(void *, char *, V3, s32, char **);
extern Obj *ButtonPressMiniGame_construct(void *, char *, V3, char **);
extern Obj *BasicPickupActor_construct(void *, char *, V3);
extern Obj *PowerUpProp_construct(void *, char *, V3);
extern Obj *FUN_002a0e30(V3, char **);
extern Obj *SatteliteDish_construct(void *, char *, V3, char **);
extern Obj *JLH_Collectible_construct(void *, char *, V3, char **);
extern Obj *SimpleAnimatedObject_construct_002a3e80(void *, char *, V3, char **);
#else
extern Obj *CritterActor_construct(void *, char *, BYREF(V3), char **);
extern Obj *TileActor_construct(void *, char *, BYREF(V3), char **);
extern Obj *BehaviorlessTileActor_construct(void *, char *, BYREF(V3), char **);
extern Obj *Weather_construct(void *, char *, BYREF(V3), char **);
extern Obj *BoostProp_construct(void *, char *, BYREF(V3));
extern Obj *Breakable_construct(void *, char *, BYREF(V3), char **);
extern Obj *BreakableCar_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *PoliceCar_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *ButtonPressMiniGame_construct(void *, char *, BYREF(V3), char **);
extern Obj *BasicPickupActor_construct(void *, char *, BYREF(V3));
extern Obj *PowerUpProp_construct(void *, char *, BYREF(V3));
extern Obj *FUN_002a0e30(BYREF(V3), char **);
extern Obj *SatteliteDish_construct(void *, char *, BYREF(V3), char **);
extern Obj *JLH_Collectible_construct(void *, char *, BYREF(V3), char **);
extern Obj *SimpleAnimatedObject_construct_002a3e80(void *, char *, BYREF(V3), char **);
#endif
extern void FUN_002a40e0(void *, char *, s32);
#ifdef __mips__
extern Obj *TeleportingColumn_construct(void *, char *, V3, char **);
extern Obj *AltDimensionPortal_construct(void *, char *, V3, char **);
#else
extern Obj *TeleportingColumn_construct(void *, char *, BYREF(V3), char **);
extern Obj *AltDimensionPortal_construct(void *, char *, BYREF(V3), char **);
#endif
extern void FUN_002a6a40(Obj *);
#ifdef __mips__
extern Obj *PlanerForceField_construct_002a7b08(void *, char **, V3, s32, s32);
extern Obj *ScientificTank_construct(void *, char *, V3, char **, s32);
extern Obj *TorcheLamp_construct(void *, char *, V3, char **);
extern Obj *BreakableAlarm_construct(void *, char *, V3, char **);
extern Obj *HydrogenGenerator_construct(void *, char *, V3, char **);
extern Obj *BreakableBarrel_construct(void *, char *, V3, char **);
extern Obj *QueenBeeFloor_construct(void *, char *, V3, char **);
extern Obj *MeteorSpawner_construct(void *, char *, s32, V3, char **);
extern Obj *LaserTrap_construct(void *, char *, s32, V3, char **);
extern Obj *IceSprayTrap_construct(void *, char *, s32, V3, char **);
extern Obj *KryptoLaserTrap_construct(void *, char *, s32, V3, char **);
extern Obj *CaveFireTrap_construct(void *, char *, s32, V3, char **);
extern Obj *BigFan_construct(void *, char *, V3, char **);
extern Obj *StasisField_construct(void *, char *, V3, char **);
extern Obj *HOJGlobe_construct(void *, char *, V3, char **);
extern Obj *APCSpawnerCar_construct(void *, char *, V3, s32, char **);
extern Obj *LightObject_construct(void *, V3, char **);
extern Obj *PoisonChamber_construct(void *, V3, char *, char **, s32);
extern void *SecretObjectShhhhh_construct(void *, V3);
extern Obj *ModelEffectActor_construct(void *, char *, V3, char **);
extern Obj *ScriptActor_construct(void *, char *, V3, s32, char **);
extern Obj *Swingable_construct(void *, char *, V3, char **);
extern Obj *Superbot_construct(void *, char *, V3, s32, char **);
extern Obj *MMPrison_construct(void *, char *, V3, s32, char **);
extern Obj *FUN_002c9a10(char *, V3, s32, char **);
extern Obj *boss_SparkPlug_construct(void *, char *, V3, char **);
extern Obj *boss_Generator_construct(void *, char *, V3, char **);
extern Obj *boss_TheKeyGrenade_construct(void *, char *, V3, s32, char **);
extern Obj *boss_TheKeyPortal_construct(void *, char *, V3, s32, char **);
extern Obj *boss_WMLeaderCritter_construct(void *, char *, V3, s32, char **);
extern Obj *boss_WMLeaderFusionGenerator_construct(void *, char *, V3, s32, char **);
extern Obj *boss_WMLeaderFusionGeneratorTrigger_construct(void *, char *, V3, s32, char **);
extern Obj *boss_WMLeaderFuseCase_construct(void *, char *, s32, V3, char **);
extern Obj *boss_HOJGun_construct(void *, char *, V3, char **);
extern Obj *boss_DoomsdayCloner_construct(void *, char *, V3, char **);
extern Obj *boss_DDCloneFromCloner_construct(void *, char *, V3, s32, char **);
extern Obj *Player1_construct(void *, V3, s32, char **);
extern Obj *charAmbient_Light_construct(void *, V3);
extern Obj *charDirectional_Light_construct(void *, V3);
extern Obj *charDirectional_LightD_construct(void *, V3);
#else
extern Obj *PlanerForceField_construct_002a7b08(void *, char **, BYREF(V3), s32, s32);
extern Obj *ScientificTank_construct(void *, char *, BYREF(V3), char **, s32);
extern Obj *TorcheLamp_construct(void *, char *, BYREF(V3), char **);
extern Obj *BreakableAlarm_construct(void *, char *, BYREF(V3), char **);
extern Obj *HydrogenGenerator_construct(void *, char *, BYREF(V3), char **);
extern Obj *BreakableBarrel_construct(void *, char *, BYREF(V3), char **);
extern Obj *QueenBeeFloor_construct(void *, char *, BYREF(V3), char **);
extern Obj *MeteorSpawner_construct(void *, char *, s32, BYREF(V3), char **);
extern Obj *LaserTrap_construct(void *, char *, s32, BYREF(V3), char **);
extern Obj *IceSprayTrap_construct(void *, char *, s32, BYREF(V3), char **);
extern Obj *KryptoLaserTrap_construct(void *, char *, s32, BYREF(V3), char **);
extern Obj *CaveFireTrap_construct(void *, char *, s32, BYREF(V3), char **);
extern Obj *BigFan_construct(void *, char *, BYREF(V3), char **);
extern Obj *StasisField_construct(void *, char *, BYREF(V3), char **);
extern Obj *HOJGlobe_construct(void *, char *, BYREF(V3), char **);
extern Obj *APCSpawnerCar_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *LightObject_construct(void *, BYREF(V3), char **);
extern Obj *PoisonChamber_construct(void *, BYREF(V3), char *, char **, s32);
extern void *SecretObjectShhhhh_construct(void *, BYREF(V3));
extern Obj *ModelEffectActor_construct(void *, char *, BYREF(V3), char **);
extern Obj *ScriptActor_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *Swingable_construct(void *, char *, BYREF(V3), char **);
extern Obj *Superbot_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *MMPrison_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *FUN_002c9a10(char *, BYREF(V3), s32, char **);
extern Obj *boss_SparkPlug_construct(void *, char *, BYREF(V3), char **);
extern Obj *boss_Generator_construct(void *, char *, BYREF(V3), char **);
extern Obj *boss_TheKeyGrenade_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *boss_TheKeyPortal_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *boss_WMLeaderCritter_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *boss_WMLeaderFusionGenerator_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *boss_WMLeaderFusionGeneratorTrigger_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *boss_WMLeaderFuseCase_construct(void *, char *, s32, BYREF(V3), char **);
extern Obj *boss_HOJGun_construct(void *, char *, BYREF(V3), char **);
extern Obj *boss_DoomsdayCloner_construct(void *, char *, BYREF(V3), char **);
extern Obj *boss_DDCloneFromCloner_construct(void *, char *, BYREF(V3), s32, char **);
extern Obj *Player1_construct(void *, BYREF(V3), s32, char **);
extern Obj *charAmbient_Light_construct(void *, BYREF(V3));
extern Obj *charDirectional_Light_construct(void *, BYREF(V3));
extern Obj *charDirectional_LightD_construct(void *, BYREF(V3));
#endif
extern s32 FUN_00320c98(char *);
#ifdef __mips__
extern Obj *Teleporter_construct(void *, V3, char **);
extern Obj *SteamVent_construct(void *, V3, char **);
extern Obj *SoundEntity_construct(void *, char *, char *, V3);
#else
extern Obj *Teleporter_construct(void *, BYREF(V3), char **);
extern Obj *SteamVent_construct(void *, BYREF(V3), char **);
extern Obj *SoundEntity_construct(void *, char *, char *, BYREF(V3));
#endif
extern double lib_fptodp(f32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern s32 lib_strcmp(char *, char *);
extern s32 lib_strcasecmp(char *, char *);
extern s32 lib_strncasecmp(char *, char *, s32);
extern char *lib_strstr(char *, char *);
extern void debug_print(s32, char *, ...);
extern void GameObject_type(void);
extern void BoostProp_type(void);
extern void PowerUpProp_type(void);
extern void SimpleAnimatedObject_type(void);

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
        gads_manager_create();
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

    return lib_dynamic_cast(vt->ti, type, 1, (char *)o + vt->off, GameObject_type, o);
}

/* construtor inline de uma classe derivada de FUN_00188550 */
static inline Obj *new_3BBE38(Obj *o, char *name, V3 *pos, char **env)
{
    V3 p = *pos;

#ifdef __mips__
    GameObject_construct_00188550(o, name, p, env);
#else
    GameObject_construct_00188550(o, name, BYREF_ARG(p), env);
#endif
    o->vt = (struct VEnt *)D_003BBE38;
    FUN_00258c58(o);
    return o;
}

/* Cria a entidade de classe `name` em `pos`, com rotação `yaw` e as propriedades `env` ("nome=valor").
 * Nomes são hipóteses. */
#ifdef __mips__
Obj *FUN_0031e888(char *name, V3 pos, s16 yaw, char **env)
{
#else
Obj *FUN_0031e888(char *name, BYREF_PARAM(V3, pos), s16 yaw, char **env)
{ BYREF_LOCAL(V3, pos)
#endif
    Obj *obj = 0;

    if (!(FUN_0019a250() || FUN_00148358(D_003EC1A0)) || FUN_00320c98(name) == 1)
        yaw -= 0x4000;

    if (IS(D_003EC1B0)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        add_flags(obj, ((s64)0x4000000000));
        handle_set(&D_003FBB98, obj);
        FUN_00121e00(obj);
    } else if (IS(D_003EC1C0)) {
        char *a = FUN_00185588(env, D_003EC1D0, 0);
        char *b = FUN_00185588(env, D_003EC1E0, 0);

#ifdef __mips__
        obj = SoundEntity_construct(NEW(0x60), a, b, pos);
#else
        obj = SoundEntity_construct(NEW(0x60), a, b, BYREF_ARG(pos));
#endif
    } else if (IS(D_003EC1F0)) {
#ifdef __mips__
        obj = SteamVent_construct(NEW(0x78), pos, env);
#else
        obj = SteamVent_construct(NEW(0x78), BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC200)) {
#ifdef __mips__
        obj = CritterActor_construct(NEW(0x2C0), name, pos, env);
#else
        obj = CritterActor_construct(NEW(0x2C0), name, BYREF_ARG(pos), env);
#endif
        if (obj)
            FUN_001288a8(obj);
    } else if (IS(D_003EC210)) {
#ifdef __mips__
        obj = Teleporter_construct(NEW(0xA8), pos, env);
#else
        obj = Teleporter_construct(NEW(0xA8), BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC220)) {
#ifdef __mips__
        obj = boss_WMLeaderCritter_construct(NEW(0x530), name, pos, yaw, env);
#else
        obj = boss_WMLeaderCritter_construct(NEW(0x530), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003F9FD8)) {
#ifdef __mips__
        obj = BigFan_construct(NEW(0x260), name, pos, env);
#else
        obj = BigFan_construct(NEW(0x260), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003F9F30)) {
#ifdef __mips__
        obj = Blocker_construct(NEW(0x60), name, pos, yaw, env);
#else
        obj = Blocker_construct(NEW(0x60), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC230)) {
#ifdef __mips__
        obj = ModelEffectActor_construct(NEW(0x98), name, pos, env);
#else
        obj = ModelEffectActor_construct(NEW(0x98), name, BYREF_ARG(pos), env);
#endif
        add_flags(obj, 0x200);
        FUN_001296e8(obj, 0, 0xE, 0, 1);
    } else if (lib_strstr(name, D_003F9FE0) || IS(D_003EC240) || lib_strstr(name, D_003EC250)) {
#ifdef __mips__
        obj = FUN_002c9a10(name, pos, yaw, env);
#else
        obj = FUN_002c9a10(name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC260)) {
#ifdef __mips__
        obj = ModelEffectActor_construct(NEW(0x98), name, pos, 0);
#else
        obj = ModelEffectActor_construct(NEW(0x98), name, BYREF_ARG(pos), 0);
#endif
        if (obj) {
            V3 a;
            V3 b;

            add_flags(obj, 0x21A00);
            VCALL(s32, obj, 4, (void *, s32), yaw);
            v3_set(&a, 0.0f, 0.0f, 1.0f);
            v3_set(&b, 0.0f, 0.0f, 0.0f);
#ifdef __mips__
            FUN_00125360(obj, a, b);
#else
            FUN_00125360(obj, BYREF_ARG(a), BYREF_ARG(b));
#endif
        }
    } else if (IS(D_003EC278)) {
#ifdef __mips__
        obj = BreakableAlarm_construct(NEW(0x150), name, pos, env);
#else
        obj = BreakableAlarm_construct(NEW(0x150), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC288)) {
#ifdef __mips__
        obj = PoliceCar_construct(NEW(0x2E0), name, pos, yaw, env);
#else
        obj = PoliceCar_construct(NEW(0x2E0), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC298)) {
#ifdef __mips__
        obj = boss_SparkPlug_construct(NEW(0x1A0), name, pos, env);
#else
        obj = boss_SparkPlug_construct(NEW(0x1A0), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC2A8)) {
#ifdef __mips__
        obj = ScientificTank_construct(NEW(0x188), name, pos, env, 0x41);
#else
        obj = ScientificTank_construct(NEW(0x188), name, BYREF_ARG(pos), env, 0x41);
#endif
    } else if (IS(D_003EC2B8)) {
#ifdef __mips__
        obj = ScientificTank_construct(NEW(0x188), name, pos, env, 0x42);
#else
        obj = ScientificTank_construct(NEW(0x188), name, BYREF_ARG(pos), env, 0x42);
#endif
    } else if (IS(D_003EC2C8)) {
#ifdef __mips__
        obj = ScientificTank_construct(NEW(0x188), name, pos, env, 0x43);
#else
        obj = ScientificTank_construct(NEW(0x188), name, BYREF_ARG(pos), env, 0x43);
#endif
    } else if (IS(D_003EC2D8)) {
#ifdef __mips__
        obj = ScientificTank_construct(NEW(0x188), name, pos, env, 0x44);
#else
        obj = ScientificTank_construct(NEW(0x188), name, BYREF_ARG(pos), env, 0x44);
#endif
        if (lib_strcasecmp(D_00575A21, D_003F9FE8) == 0) {
            V3 target;
            V3 d;

            v3_set(&target, 1139.0f, 1624.0f, 0.0f);
            v3_set(&d, target.x - pos.x, target.y - pos.y, target.z - pos.z);
            if (sqrtf(d.x * d.x + d.y * d.y) < 60.0f)
#ifdef __mips__
                FUN_00129bd0(SecretObjectShhhhh_construct(NEW(0x68), pos), pos);
#else
                FUN_00129bd0(SecretObjectShhhhh_construct(NEW(0x68), BYREF_ARG(pos)), BYREF_ARG(pos));
#endif
        }
    } else if (IS(D_003EC2E8)) {
#ifdef __mips__
        obj = ScientificTank_construct(NEW(0x188), name, pos, env, 0x45);
#else
        obj = ScientificTank_construct(NEW(0x188), name, BYREF_ARG(pos), env, 0x45);
#endif
    } else if (IS(D_003EC2F8)) {
#ifdef __mips__
        obj = TorcheLamp_construct(NEW(0xE0), name, pos, env);
#else
        obj = TorcheLamp_construct(NEW(0xE0), name, BYREF_ARG(pos), env);
#endif
    } else if (lib_strstr(name, D_003EC310) || lib_strstr(name, D_003EC320)) {
#ifdef __mips__
        obj = QueenBeeFloor_construct(NEW(0x118), name, pos, env);
#else
        obj = QueenBeeFloor_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC330)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            add_flags(obj, ((s64)0x1000000000));
            FUN_00121e00(obj);
        }
    } else if (IS(D_003EC340)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            f32 radius = 100.0f;
            s32 found;
            struct Key k0, k1, k2;

            FIND_VALUE(found, D_003EC350, obj->name, D_003F9FF0)
            if (found)
                radius = read_float(D_003EC350, obj->name, D_003F9FF0);
#ifdef __mips__
            FUN_0012af60(obj, 0, ((s64)0x800000000), 120.0f, radius);
#else
            FUN_0012af60(obj, 120.0f, radius, 0, ((s64)0x800000000));
#endif
        }
    } else if (IS(D_003EC360)) {
#ifdef __mips__
        obj = SatteliteDish_construct(NEW(0x128), name, pos, env);
#else
        obj = SatteliteDish_construct(NEW(0x128), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC370)) {
#ifdef __mips__
        obj = Swingable_construct(NEW(0xD8), name, pos, env);
#else
        obj = Swingable_construct(NEW(0xD8), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            add_flags(obj, 0x1000);
            FUN_001233b0(obj, 1);
        }
    } else if (IS(D_003EC380)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            add_flags(obj, 0x1000);
            FUN_00128400(obj, 1, 0x78, 2);
            FUN_00128400(obj, 2, 0x78, 0);
            FUN_00128400(obj, 3, 0x78, 4);
            FUN_00128400(obj, 4, 0x78, 0);
        }
    } else if (IS(D_003EC390)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            add_flags(obj, 0x1000);
            FUN_001233b0(obj, 2);
        }
    } else if (IS(D_003EC3A0)) {
#ifdef __mips__
        obj = SimpleAnimatedObject_construct_002a3e80(NEW(0x180), name, pos, env);
#else
        obj = SimpleAnimatedObject_construct_002a3e80(NEW(0x180), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            FUN_002a40e0(dyncast(obj, SimpleAnimatedObject_type), D_003EC3B0, 0x1001);
            FUN_0012a3e0(obj, 13.5f, 10.0f, 0.0f, 30.0f);
        }
    } else if (IS(D_003EC3C0)) {
#ifdef __mips__
        obj = boss_WMLeaderFusionGeneratorTrigger_construct(NEW(0xB0), name, pos, yaw, env);
#else
        obj = boss_WMLeaderFusionGeneratorTrigger_construct(NEW(0xB0), name, BYREF_ARG(pos), yaw, env);
#endif
        if (obj) {
            FUN_00128400(obj, 0, 0x78, 2);
            FUN_00128400(obj, 1, 0x78, 4);
        }
    } else if (IS(D_003EC3D0)) {
#ifdef __mips__
        obj = BreakableBarrel_construct(NEW(0x148), name, pos, env);
#else
        obj = BreakableBarrel_construct(NEW(0x148), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC3E0)) {
#ifdef __mips__
        obj = HydrogenGenerator_construct(NEW(0x2E0), name, pos, env);
#else
        obj = HydrogenGenerator_construct(NEW(0x2E0), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            add_flags(obj, ((s64)0x1000000000));
            FUN_00121e00(obj);
        }
    } else if (IS(D_003EC3F0)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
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
#ifdef __mips__
        obj = TeleportingColumn_construct(NEW(0x1D0), name, pos, env);
#else
        obj = TeleportingColumn_construct(NEW(0x1D0), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC410)) {
#ifdef __mips__
        obj = APCSpawnerCar_construct(NEW(0x2F0), name, pos, yaw, env);
#else
        obj = APCSpawnerCar_construct(NEW(0x2F0), name, BYREF_ARG(pos), yaw, env);
#endif
        if (obj) {
            add_flags(obj, ((s64)0x1000002000));
            FUN_00121e00(obj);
        }
    } else if (IS(D_003EC420)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            s32 i;

            for (i = 2; i < 8; i++) {
                s32 t = rnd() % 60 * 3 + 60;

                FUN_00128400(obj, i, t, rnd() % 2 ? 0 : 1);
            }
        }
    } else if (IS(D_003EC430)) {
#ifdef __mips__
        obj = boss_Generator_construct(NEW(0x2E0), name, pos, env);
#else
        obj = boss_Generator_construct(NEW(0x2E0), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC448)) {
#ifdef __mips__
        obj = QueenBeeFloor_construct(NEW(0x118), name, pos, env);
#else
        obj = QueenBeeFloor_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC458)) {
#ifdef __mips__
        obj = ButtonPressMiniGame_construct(NEW(0xC8), name, pos, env);
#else
        obj = ButtonPressMiniGame_construct(NEW(0xC8), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003F9FF8)) {
#ifdef __mips__
        obj = CaveFireTrap_construct(NEW(0xA8), name, yaw, pos, env);
#else
        obj = CaveFireTrap_construct(NEW(0xA8), name, yaw, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC038)) {
#ifdef __mips__
        obj = charAmbient_Light_construct(NEW(0x58), pos);
#else
        obj = charAmbient_Light_construct(NEW(0x58), BYREF_ARG(pos));
#endif
    } else if (IS(D_003EC050)) {
#ifdef __mips__
        obj = charDirectional_Light_construct(NEW(0x58), pos);
#else
        obj = charDirectional_Light_construct(NEW(0x58), BYREF_ARG(pos));
#endif
    } else if (IS(D_003EC068)) {
#ifdef __mips__
        obj = charDirectional_LightD_construct(NEW(0x58), pos);
#else
        obj = charDirectional_LightD_construct(NEW(0x58), BYREF_ARG(pos));
#endif
    } else if (IS(D_003EC080)) {
        D_003F6EB0 = (s32)pos.x | ((s32)pos.y << 8) | ((s32)pos.z << 16) | 0x80000000;
    } else if (IS(D_003EC0E0)) {
        FUN_00119a28(env);
    } else if (IS(D_003EC470)) {
#ifdef __mips__
        obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
        obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        if (obj)
#ifdef __mips__
            FUN_00135d40(obj, 0.05f);
#else
            FUN_00135d40(0.05f, obj);
#endif
    } else if (IS(D_003FA000)) {
#ifdef __mips__
        obj = StaticFire_construct_00149ea8(NEW(0x4B8), pos, yaw, env);
#else
        obj = StaticFire_construct_00149ea8(NEW(0x4B8), BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC480)) {
#ifdef __mips__
        obj = boss_WMLeaderFuseCase_construct(NEW(0x180), name, yaw, pos, env);
#else
        obj = boss_WMLeaderFuseCase_construct(NEW(0x180), name, yaw, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003FA008)) {
#ifdef __mips__
        obj = KryptoLaserTrap_construct(NEW(0xB0), name, yaw, pos, env);
#else
        obj = KryptoLaserTrap_construct(NEW(0xB0), name, yaw, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC490)) {
#ifdef __mips__
        obj = LaserTrap_construct(NEW(0xA8), name, yaw, pos, env);
#else
        obj = LaserTrap_construct(NEW(0xA8), name, yaw, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003F9F40)) {
#ifdef __mips__
        obj = LightObject_construct(NEW(0x60), pos, env);
#else
        obj = LightObject_construct(NEW(0x60), BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003F9F28)) {
#ifdef __mips__
        FUN_001666a8(pos, yaw, env);
#else
        FUN_001666a8(BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003FA010)) {
#ifdef __mips__
        obj = SimpleAnimatedObject_construct_002a3e80(NEW(0x180), name, pos, env);
#else
        obj = SimpleAnimatedObject_construct_002a3e80(NEW(0x180), name, BYREF_ARG(pos), env);
#endif
        if (obj) {
            FUN_002a40e0(dyncast(obj, SimpleAnimatedObject_type), D_003EC4A0, 0x1001);
            add_flags(obj, 0x200);
        }
    } else if (IS(D_003EC4B0)) {
        s32 n;

#ifdef __mips__
        obj = SimpleAnimatedObject_construct_002a3e80(NEW(0x180), name, pos, env);
#else
        obj = SimpleAnimatedObject_construct_002a3e80(NEW(0x180), name, BYREF_ARG(pos), env);
#endif
        add_flags(obj, 0x200);
        n = FUN_00180d48(VCALL0(void *, VCALL0(Obj *, obj, 39), 2));
        if (n > 0) {
            s32 step = n / 3;
            s32 i;

            for (i = 0; i < 3; i++)
                FUN_001296e8(obj, 6, n, i * step, 0);
        }
    } else if (IS(D_003F9F48)) {
#ifdef __mips__
        obj = MeteorSpawner_construct(NEW(0x70), name, yaw, pos, env);
#else
        obj = MeteorSpawner_construct(NEW(0x70), name, yaw, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC4C0)) {
#ifdef __mips__
        obj = IceSprayTrap_construct(NEW(0xB8), name, yaw, pos, env);
#else
        obj = IceSprayTrap_construct(NEW(0xB8), name, yaw, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC4D0)) {
#ifdef __mips__
        obj = TileActor_construct(NEW(0x338), D_003FA018, pos, env);
#else
        obj = TileActor_construct(NEW(0x338), D_003FA018, BYREF_ARG(pos), env);
#endif
        FUN_002a6a40(obj);
    } else if (IS(D_003EC4E0)) {
#ifdef __mips__
        obj = AltDimensionPortal_construct(NEW(0xD0), D_003FA020, pos, env);
#else
        obj = AltDimensionPortal_construct(NEW(0xD0), D_003FA020, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC4F0)) {
#ifdef __mips__
        obj = PlanerForceField_construct_002a7b08(NEW(0x78), env, pos, yaw, 1);
#else
        obj = PlanerForceField_construct_002a7b08(NEW(0x78), env, BYREF_ARG(pos), yaw, 1);
#endif
    } else if (IS(D_003EC508)) {
#ifdef __mips__
        obj = PoisonChamber_construct(NEW(0x60), pos, name, env, yaw);
#else
        obj = PoisonChamber_construct(NEW(0x60), BYREF_ARG(pos), name, env, yaw);
#endif
    } else if (IS(D_003EC518)) {
#ifdef __mips__
        FUN_00253af8(env, pos);
#else
        FUN_00253af8(env, BYREF_ARG(pos));
#endif
    } else if (IS(D_003EC528)) {
#ifdef __mips__
        obj = JLH_Collectible_construct(NEW(0xA0), name, pos, env);
#else
        obj = JLH_Collectible_construct(NEW(0xA0), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC538)) {
#ifdef __mips__
        obj = Player1_construct(NEW(0x58), pos, yaw, env);
#else
        obj = Player1_construct(NEW(0x58), BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC548)) {
        obj = new_3BBE38(NEW(0x58), name, &pos, env);
    } else if (IS(D_003EC558)) {
#ifdef __mips__
        obj = PushTrigger_construct(NEW(0x58), pos, D_003F7368->f70 ? yaw : 0, env);
#else
        obj = PushTrigger_construct(NEW(0x58), BYREF_ARG(pos), D_003F7368->f70 ? yaw : 0, env);
#endif
    } else if (IS(D_003EC568)) {
#ifdef __mips__
        obj = StasisField_construct(NEW(0xA8), name, pos, env);
#else
        obj = StasisField_construct(NEW(0xA8), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003FA028)) {
#ifdef __mips__
        obj = Trigger_construct(NEW(0x88), pos, env);
#else
        obj = Trigger_construct(NEW(0x88), BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC578)) {
#ifdef __mips__
        obj = TriggerParams_construct(NEW(0x60), pos, env);
#else
        obj = TriggerParams_construct(NEW(0x60), BYREF_ARG(pos), env);
#endif
    } else if (lib_strncasecmp(name, D_003FA030, 7) == 0 && (name[7] == 0 || name[8] == 0)) {
#ifdef __mips__
        obj = Weather_construct(NEW(0x2C0), name, pos, env);
#else
        obj = Weather_construct(NEW(0x2C0), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC588) || IS(D_003EC598)) {
#ifdef __mips__
        FUN_0010a340(D_003FABF8, FUN_00185588(env, D_003F9F58, 0), pos, yaw, env);
#else
        FUN_0010a340(D_003FABF8, FUN_00185588(env, D_003F9F58, 0), BYREF_ARG(pos), yaw, env);
#endif
    } else if (lib_strstr(name, D_003EC5A8)) {
#ifdef __mips__
        obj = CheckPoint_construct(NEW(0x108), name, pos, env);
#else
        obj = CheckPoint_construct(NEW(0x108), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003FA038)) {
#ifdef __mips__
        obj = FUN_002a0e30(pos, env);
#else
        obj = FUN_002a0e30(BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC5B8)) {
        f32 speed = 500.0f;

#ifdef __mips__
        obj = boss_TheKeyPortal_construct(NEW(0x110), D_003EC5C8, pos, yaw, env);
#else
        obj = boss_TheKeyPortal_construct(NEW(0x110), D_003EC5C8, BYREF_ARG(pos), yaw, env);
#endif
        clear_flags(obj, 0x200);
        VCALL(void, VCALL0(Obj *, obj, 41), 10, (void *, f32), speed);
        VCALL(void, VCALL0(Obj *, obj, 41), 8, (void *, f32), speed);
        obj->fE8 = 4;
        VCALL(s32, obj, 4, (void *, s32), yaw);
        lump_get(D_003EC5D8);
        lump_get(D_003EC5E8);
        FUN_00265ed0(obj);
        return obj;
    } else if (IS(D_003EC5C8)) {
#ifdef __mips__
        obj = boss_TheKeyPortal_construct(NEW(0x110), name, pos, yaw, env);
#else
        obj = boss_TheKeyPortal_construct(NEW(0x110), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC5F8)) {
#ifdef __mips__
        obj = boss_TheKeyGrenade_construct(NEW(0x298), name, pos, yaw, env);
#else
        obj = boss_TheKeyGrenade_construct(NEW(0x298), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003FA040)) {
#ifdef __mips__
        obj = boss_HOJGun_construct(NEW(0x3E0), name, pos, env);
#else
        obj = boss_HOJGun_construct(NEW(0x3E0), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC608)) {
#ifdef __mips__
        obj = boss_DoomsdayCloner_construct(NEW(0x3D0), name, pos, env);
#else
        obj = boss_DoomsdayCloner_construct(NEW(0x3D0), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC618)) {
#ifdef __mips__
        obj = HOJGlobe_construct(NEW(0x2D8), name, pos, env);
#else
        obj = HOJGlobe_construct(NEW(0x2D8), name, BYREF_ARG(pos), env);
#endif
    } else if (IS(D_003EC628)) {
#ifdef __mips__
        obj = boss_DDCloneFromCloner_construct(NEW(0x498), name, pos, yaw, env);
#else
        obj = boss_DDCloneFromCloner_construct(NEW(0x498), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC640)) {
#ifdef __mips__
        obj = Superbot_construct(NEW(0x4A8), name, pos, yaw, env);
#else
        obj = Superbot_construct(NEW(0x4A8), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003EC650)) {
#ifdef __mips__
        obj = MMPrison_construct(NEW(0x490), name, pos, yaw, env);
#else
        obj = MMPrison_construct(NEW(0x490), name, BYREF_ARG(pos), yaw, env);
#endif
    } else if (IS(D_003FA048)) {
#ifdef __mips__
        obj = boss_WMLeaderFusionGenerator_construct(NEW(0x178), name, pos, yaw, env);
#else
        obj = boss_WMLeaderFusionGenerator_construct(NEW(0x178), name, BYREF_ARG(pos), yaw, env);
#endif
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
#ifdef __mips__
                obj = BreakableCar_construct(NEW(0x228), name, pos, yaw, env);
#else
                obj = BreakableCar_construct(NEW(0x228), name, BYREF_ARG(pos), yaw, env);
#endif
            else
#ifdef __mips__
                obj = Breakable_construct(NEW(0x118), name, pos, env);
#else
                obj = Breakable_construct(NEW(0x118), name, BYREF_ARG(pos), env);
#endif
        } else if (isC0) {
#ifdef __mips__
            obj = Swingable_construct(NEW(0xD8), name, pos, env);
#else
            obj = Swingable_construct(NEW(0xD8), name, BYREF_ARG(pos), env);
#endif
        } else {
            if (kind) {
                if (lib_strcasecmp(kind, D_003EC6A0) == 0) {
#ifdef __mips__
                    obj = ScriptActor_construct(NEW(0x488), name, pos, yaw, env);
#else
                    obj = ScriptActor_construct(NEW(0x488), name, BYREF_ARG(pos), yaw, env);
#endif
                    goto created;
                } else if (lib_strcasecmp(kind, D_003FA068) == 0) {
#ifdef __mips__
                    obj = PowerUpProp_construct(NEW(0xB8), name, pos);
#else
                    obj = PowerUpProp_construct(NEW(0xB8), name, BYREF_ARG(pos));
#endif
                    FUN_002537d8(obj ? dyncast(obj, PowerUpProp_type) : 0);
                    goto created;
                } else if (lib_strcasecmp(kind, D_003FA070) == 0) {
#ifdef __mips__
                    obj = BoostProp_construct(NEW(0xF8), name, pos);
#else
                    obj = BoostProp_construct(NEW(0xF8), name, BYREF_ARG(pos));
#endif
                    FUN_002537d8(obj ? dyncast(obj, BoostProp_type) : 0);
                    goto created;
                } else if (lib_strcasecmp(kind, D_003EC6B0) == 0) {
#ifdef __mips__
                    obj = TileActor_construct(NEW(0x338), name, pos, env);
#else
                    obj = TileActor_construct(NEW(0x338), name, BYREF_ARG(pos), env);
#endif
                    goto created;
                } else if (lib_strcasecmp(kind, D_003EC6C0) == 0) {
#ifdef __mips__
                    obj = BehaviorlessTileActor_construct(NEW(0x1C8), name, pos, env);
#else
                    obj = BehaviorlessTileActor_construct(NEW(0x1C8), name, BYREF_ARG(pos), env);
#endif
                    goto created;
                } else if (lib_strcasecmp(kind, D_003FA078) == 0) {
#ifdef __mips__
                    obj = CritterActor_construct(NEW(0x2C0), name, pos, env);
#else
                    obj = CritterActor_construct(NEW(0x2C0), name, BYREF_ARG(pos), env);
#endif
                    goto created;
                }
            }
            if (breakable) {
#ifdef __mips__
                obj = BasicPickupActor_construct(NEW(0xB8), name, pos);
#else
                obj = BasicPickupActor_construct(NEW(0xB8), name, BYREF_ARG(pos));
#endif
            } else if (known) {
#ifdef __mips__
                obj = ModelEffectActor_construct(NEW(0x98), name, pos, env);
#else
                obj = ModelEffectActor_construct(NEW(0x98), name, BYREF_ARG(pos), env);
#endif
                add_flags(obj, 0x200);
                if (lib_strcmp(name, D_003EC6D0) == 0)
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
            Obj *child = FUN_0031e888(FUN_001889d8(obj, D_003EC6E0, 0), BYREF_ARG(pos), yaw, 0);

            if (child)
                FUN_00188fd0(child, ((s64)0x2004000200));
        }
    }
    debug_print(0x80, D_003EC6F0, name, lib_fptodp(pos.x), lib_fptodp(pos.y), lib_fptodp(pos.z),
                 obj ? D_003FA080 : D_003EC718);
    return obj;
}
