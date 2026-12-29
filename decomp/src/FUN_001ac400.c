/* Local typedefs: the table tests of earlier batches reject include directives in this range. */
#include "../include/function_names.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

/* g++ 2.95 virtual table entry: { delta, index, function }. */
struct VEnt { s16 delta; s16 index; void *fn; };
struct Db { struct VEnt *vt; };
struct Key { s32 name; s32 hash; s32 pad[2]; };

typedef s32 (*FindFn)(void *, struct Key *, struct Key *, struct Key *);
typedef f32 (*ValueFn)(void *, struct Key *, struct Key *, struct Key *);

struct Mod { u8 kind; u8 value; };
struct Power { u8 count; struct Mod mods[5]; };
struct CharPowers { struct Power powers[10]; char pad[10]; };
struct PlayerSlot { s32 character; char pad[0xB4]; };

extern struct Db *D_003F7540;
extern struct PlayerSlot D_006C2D60[];
extern struct CharPowers D_003A5CF4[];
extern char *D_003A6440[];
extern char D_003F8280[];
extern char D_003D4BE0[];
extern u32 D_003F7278;

extern void gads_manager_create(void);
extern void string_key_make(struct Key *, char *);
extern s32 FUN_001cd0c0(struct PlayerSlot *);
extern char *FUN_001aa628(s32, s32);
extern s32 lib_strcasecmp(char *, char *);
extern void lib_strcpy(char *, char *);
extern void lib_strcat(char *, char *);

static inline struct Db *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
}

/* The lookup is a macro and the read an inline function: that split gives the
   game's stack layout and its caching of the key addresses. */
#define FIND_VALUE(found, name, field, keys)                         \
    {                                                                \
        struct Db *db = get_db();                                    \
        struct VEnt *e = &db->vt[15];                                \
        void *self = (char *)db + e->delta;                          \
                                                                     \
        FUN_001a74d8(&keys[0], name);                                \
        FUN_001a74d8(&keys[1], field);                               \
        FUN_001a74d8(&keys[2], table);                               \
        found = ((FindFn)e->fn)(self, &keys[0], &keys[1], &keys[2]); \
    }

static inline f32 read_value(char *name, char *field, char *table)
{
    struct Db *db = get_db();
    struct VEnt *e = &db->vt[10];
    void *self = (char *)db + e->delta;
    struct Key k[3];

    string_key_make(&k[0], name);
    string_key_make(&k[1], field);
    string_key_make(&k[2], table);
    return ((ValueFn)e->fn)(self, &k[0], &k[1], &k[2]);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

/* Rolls the chance (stat D_003F8280) of the power `power`, raised by the character's
   modifiers of kind 5. Returns 1 when the roll succeeds. Names are hypotheses. */
s32 FUN_001ac400(u8 character, char *power, s32 unused, char *table)
{
    f32 chance;
    s32 count;
    s32 i;
    s32 known;

    {
        struct Key first[3];
        s32 found;

        FIND_VALUE(found, power, D_003F8280, first)
        if (!found)
            return 0;
        known = 0;
        chance = read_value(power, D_003F8280, table);
    }
    count = FUN_001cd0c0(character == D_006C2D60[0].character ? &D_006C2D60[0] : &D_006C2D60[1]);
    for (i = 0; i < count; i++) {
        struct CharPowers *own = &D_003A5CF4[character];
        struct Power *entry = &own->powers[i];

        if (entry && lib_strcasecmp(power, FUN_001aa628(character, i)) == 0) {
            char key[0x40];
            s32 j;

            lib_strcpy(key, power);
            lib_strcat(key, D_003D4BE0);
            for (j = 0; j < entry->count; j++) {
                if (entry->mods[j].kind == 5) {
                    char *mod = D_003A6440[entry->mods[j].value];

                    if (!known) {
                        struct Key third[3];
                        s32 found;

                        FIND_VALUE(found, key, mod, third)
                        if (!found)
                            break;
                        chance += read_value(key, mod, table);
                        known = 1;
                    } else {
                        chance += read_value(key, mod, table);
                    }
                }
            }
            if (frand() < chance)
                return 1;
            return 0;
        }
    }
    return 0;
}
