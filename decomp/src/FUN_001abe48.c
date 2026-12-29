#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Boost {
    u8 type;
    u8 quality;
} Boost;

typedef struct Power {
    u8 rank;
    Boost slot[5];
} Power;

typedef struct Hero {
    u8 pad0[0x14];
    Power power[9];
    u8 pad77;
} Hero;

struct Prefix {
    u32 a;
    u16 b;
    u8 c;
};

extern Hero D_003A5CE0[];
extern struct Prefix D_003F8268[];
extern char D_003F8270[];
extern const char *D_003A6420[];
extern void lib_strcat(char *, const char *);
extern void lib_sprintf(char *, const char *, s32);
extern void FUN_00171798(char *);

static inline void setBoost(s32 h, s32 p, s32 s, const Boost *b) {
    Boost *d = &D_003A5CE0[h].power[p].slot[s];

    d->quality = b->quality;
    d->type = b->type;
}

static inline void prefix(char *d) {
    struct Prefix *q = D_003F8268;
    struct Prefix *p = (struct Prefix *)d;

    p->a = q->a;
    p->b = q->b;
    p->c = q->c;
}

void hero_set_boost(s32 hero, s32 power, s32 slot, Boost *boost) {
    char name[32];
    char num[16];

    setBoost(hero, power, slot, boost);
    prefix(name);
    lib_strcat(name, D_003A6420[boost->type]);
    lib_sprintf(num, D_003F8270, boost->quality);
    lib_strcat(name, num);
    FUN_00171798(name);
}
