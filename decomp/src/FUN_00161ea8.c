#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003FAB88, 4");
asm(".extern D_003FABF8, 4");
asm(".extern D_003F75A4, 4");
asm(".extern D_003F6DF8, 4");

struct VEnt { s16 delta; s16 index; void *fn; };
struct Db { struct VEnt *vt; };
struct Key { s32 name; s32 hash; s32 pad[2]; };

typedef f32 (*ValueFn)(void *, struct Key *, struct Key *, struct Key *);

extern struct Db *D_003F7540;
extern char D_003CE358[];
extern char D_003F7738[];
extern char D_003F7740[];
extern char D_005743F0[];
extern s32 D_003FAB88;
extern char *D_003FABF8;
extern s32 D_003FACD4;
extern s32 D_003FACDC;
extern s32 D_003FACCC;
extern s32 D_003FACD0;
extern s32 D_003FACD8;
extern s32 D_003F7E04;
extern s32 D_003F7E00;
extern s32 D_003FACC0;
extern s32 D_003FACC8;
extern s32 D_003FACC4;
extern s32 D_003FAC38;
extern s32 D_003F75A4;
extern s32 D_003FAC4C;
extern s32 D_003FAC48;
extern s32 D_003F6DF8;
extern s16 D_003F8604;

extern void gads_manager_create(void);
extern void string_key_make(struct Key *, char *);
extern void FUN_00109690(char *);
extern void FUN_00161e50(void);
extern void FUN_001695d8(void);
extern void pathfinding_create(void);
extern void FUN_0032f7c8(void);
extern s32 card_command(s32, s32, s32);
extern void FUN_001ad660(void);
extern void FUN_00199fc0(void);
extern void FUN_00119880(void);
extern void FUN_001ad2b0(s32);

static inline struct Db *get_db(void)
{
    if (D_003F7540 == 0)
        gads_manager_create();
    return D_003F7540;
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

void FUN_00161ea8(void)
{
    if (!D_003FAB88) {
        FUN_00109690(D_005743F0);
        D_003FAB88 = 1;
    }
    D_003FABF8 = D_005743F0;
    FUN_00161e50();
//BEGIN
    D_003FAC38 = 0;
    D_003FACD0 = 0x80;
    D_003FACC0 = 0x40;
    D_003F75A4 = 0;
    D_003FAC4C = 0;
    D_003FACC8 = 0x10;
    D_003FACC4 = 0x7E;
    D_003FAC48 = 0;
    D_003FACD4 = 0x7D;
    D_003FACD8 = 0x7E;
    D_003F6DF8 = 0;
    D_003FACCC = 0x7C;
    D_003FACDC = 0x7C;
    D_003F7E04 = 0x40;
    D_003F7E00 = 0x10;
//END
    FUN_001695d8();
    pathfinding_create();
    FUN_0032f7c8();
    card_command(0, 0, 0);
    FUN_001ad660();
    FUN_00199fc0();
    FUN_00119880();
    FUN_001ad2b0(0);
    D_003F8604 = (s32)(read_value(D_003CE358, D_003F7738, D_003F7740) * 60.0f);
}
